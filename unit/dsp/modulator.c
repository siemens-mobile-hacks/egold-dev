#include "dsp/dsp-hw.h"
#include "test.h"

// The unit reads one bit of the RAM each 384 module clocks. The module clock is 26 MHz after a reset.
#define BIT_CLOCKS 384
#define PASS_US (TEAK_MODULATOR_RAM_SIZE * (uint32_t) BIT_CLOCKS / (CPU_OSC_FREQ / 1000000))
#define TOLERANCE_US 200

static uint32_t wait_for_interrupt(void) {
	stopwatch_t start = stopwatch_get();
	while (!(dsp_hw_read_data(TEAK_INT_FINT1) & TEAK_INT_FINT1_MODU)) {
		if (stopwatch_elapsed_us(start) > PASS_US * 2)
			break;
	}
	uint32_t elapsed = stopwatch_elapsed_us(start);
	dsp_hw_write_data(TEAK_INT_RINT1, TEAK_INT_RINT1_MODU);
	return elapsed;
}

static void test_pass(uint16_t interrupt_address) {
	dsp_hw_write_data(TEAK_MOD_INT_ADDR, interrupt_address);
	dsp_hw_write_data(TEAK_MOD_CTRL, TEAK_MOD_CTRL_MSWACT);
	uint16_t active = dsp_hw_read_data(TEAK_MOD_STAT);
	dsp_hw_write_data(TEAK_INT_RINT1, TEAK_INT_RINT1_MODU);
	wait_for_interrupt();
	uint32_t first = wait_for_interrupt();
	uint32_t second = wait_for_interrupt();
	dsp_hw_write_data(TEAK_MOD_CTRL, 0);
	test_eq_u32("the unit is active", TEAK_MOD_STAT_MSTAT, active);
	test_check("the interrupt comes once in a pass",
		test_in_range(first, PASS_US - TOLERANCE_US, PASS_US + TOLERANCE_US));
	test_check("the interrupt repeats", test_in_range(second, PASS_US - TOLERANCE_US, PASS_US + TOLERANCE_US));
	test_eq_u32("the stopped unit is not active", 0, dsp_hw_read_data(TEAK_MOD_STAT));
}

static void test_position(void) {
	uint16_t address = 0x80;
	dsp_hw_write_data(TEAK_MOD_INT_ADDR, address);
	dsp_hw_write_data(TEAK_MOD_CTRL, TEAK_MOD_CTRL_MSWACT);
	dsp_hw_write_data(TEAK_INT_RINT1, TEAK_INT_RINT1_MODU);
	wait_for_interrupt();
	dsp_hw_write_data(TEAK_MOD_INT_ADDR, address * 2);
	test_check("the interrupt address moves the interrupt",
		test_in_range(wait_for_interrupt(), PASS_US / 4 - TOLERANCE_US, PASS_US / 4 + TOLERANCE_US));
	dsp_hw_write_data(TEAK_MOD_CTRL, 0);
}

int main(void) {
	test_start("DSP modulator timing");
	if (!dsp_hw_reset())
		return test_finish();
	test_category("Interrupt at the start of the RAM");
	test_pass(0);
	test_category("Interrupt inside the RAM");
	test_pass(0x9C);
	test_position();
	return test_finish();
}
