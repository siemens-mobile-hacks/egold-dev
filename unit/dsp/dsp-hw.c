#include "dsp/dsp-hw.h"

#include "test.h"

#define WINDOW_INDEX 2
#define WINDOW_SIZE_1K 2
#define VERSION_TIMEOUT_US 10000
#define COMMAND_TIMEOUT_MS 20
#define PROGRAM_TIMEOUT_MS 100

static bool submit_command(void) {
	if (MCS_MCU_CFSTA & MCS_MCU_CFSTA_CFSTA0)
		return false;
	MCS_MCU_CFS = MCS_MCU_CFS_CFS0;
	INTR_EXT_MCU_DSP_INT_ACK = 1 << INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_IRQ_SHIFT;
	INTR_EXT_MCU_DSP_INT_ACK = 0;
	stopwatch_t start = stopwatch_get();
	while (MCS_MCU_CFSTA & MCS_MCU_CFSTA_CFSTA0) {
		if (stopwatch_elapsed_us(start) >= COMMAND_TIMEOUT_MS * 1000UL)
			return test_check("DSP answers a boot command", false);
		test_watchdog_reset();
	}
	return true;
}

bool dsp_hw_reset(void) {
	XBUS_XADRS1_(WINDOW_INDEX) = ((DSP_HW_SHARED_ADDRESS >> 8) << XBUS_XADRS1__RGSAD_SHIFT) | WINDOW_SIZE_1K;
	XBUS_XBCON1_(WINDOW_INDEX) = XBUS_XBCON1_0;
	INTR_EXT_MCU_DSP_INT_ACK = 0;
	MCS_MCU_CFR = UINT16_MAX;
	DSP_HW_SHARED[0] = 0;
	DSP_HW_SHARED[1] = 0;

	CGU_DSP_CTRL |= CGU_DSP_CTRL_RESET;
	test_delay_us(10);
	CGU_DSP_CTRL &= ~CGU_DSP_CTRL_RESET;

	stopwatch_t start = stopwatch_get();
	while (DSP_HW_SHARED[0] != DSP_HW_ROM_VERSION || DSP_HW_SHARED[1] != DSP_HW_HARDWARE_VERSION) {
		if (stopwatch_elapsed_us(start) >= VERSION_TIMEOUT_US)
			return test_check("DSP writes its versions after a reset", false);
	}
	test_delay_us(100);
	return true;
}

static bool submit_transfer(enum dsp_command command, uint16_t address, uint16_t words) {
	DSP_HW_SHARED[0] = command;
	DSP_HW_SHARED[1] = address;
	DSP_HW_SHARED[2] = words;
	return submit_command();
}

bool dsp_hw_read(enum dsp_command command, uint16_t address, uint16_t *values, uint16_t words) {
	if (!submit_transfer(command, address, words))
		return false;
	for (uint16_t i = 0; i < words; i++)
		values[i] = DSP_HW_SHARED[DSP_HW_DATA_INDEX + i];
	return true;
}

bool dsp_hw_write(enum dsp_command command, uint16_t address, const uint16_t *values, uint16_t words) {
	for (uint16_t i = 0; i < words; i++)
		DSP_HW_SHARED[DSP_HW_DATA_INDEX + i] = values[i];
	return submit_transfer(command, address, words);
}

uint16_t dsp_hw_read_data(uint16_t address) {
	uint16_t value = 0;
	dsp_hw_read(DSP_COMMAND_DREAD, address, &value, 1);
	return value;
}

void dsp_hw_write_data(uint16_t address, uint16_t value) {
	dsp_hw_write(DSP_COMMAND_DLOAD, address, &value, 1);
}

static uint16_t read_image_word(dsp_image_t *data) {
	return data[0] | ((uint16_t) data[1] << 8);
}

dsp_image_t *dsp_hw_run_image(dsp_image_t *image) {
	while (true) {
		enum dsp_command command = read_image_word(image);
		uint16_t address = read_image_word(image + 2);
		if (command == DSP_COMMAND_BRANCH) {
			DSP_HW_SHARED[0] = command;
			DSP_HW_SHARED[1] = address;
			return submit_command() ? image + 4 : NULL;
		}

		uint16_t words = read_image_word(image + 4);
		image += 6;
		for (uint16_t i = 0; i < words; i++)
			DSP_HW_SHARED[DSP_HW_DATA_INDEX + i] = read_image_word(image + i * 2);
		if (!submit_transfer(command, address, words))
			return NULL;
		image += words * 2;
	}
}

dsp_image_t *dsp_hw_execute_image(dsp_image_t *image, uint16_t done_index) {
	DSP_HW_SHARED[done_index] = 0;
	dsp_image_t *end = dsp_hw_run_image(image);
	if (end == NULL)
		return NULL;
	stopwatch_t start = stopwatch_get();
	while (DSP_HW_SHARED[done_index] != DSP_HW_DONE) {
		if (stopwatch_elapsed_us(start) >= PROGRAM_TIMEOUT_MS * 1000UL)
			return NULL;
	}
	return end;
}
