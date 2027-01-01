#include "dsp/dsp-hw.h"
#include "dsp/acs.inc"
#include "test.h"

#define STEPS 12
#define PORTS 4
#define INPUT_ADDRESS 0x1000
#define OUTPUT_ADDRESS 0x1100
#define DONE_INDEX (TEAK_SHARED_RAM_SIZE - 1)

struct step {
	uint16_t input[PORTS];
	uint16_t output[PORTS];
};

// The next metrics of the paths A and B, the branch metric, the common metric and then ext0-ext3.
static const struct step DECISION_STEPS[STEPS] = {
	{ { 0x0100, 0x0200, 0x0010, 0x0005 }, { 0x0035, 0x001B, 0x48D1, 0x0040 } },
	{ { 0x0300, 0x0100, 0x0020, 0x0007 }, { 0x01E7, 0x0219, 0x2347, 0x0040 } },
	{ { 0x7FF0, 0x0000, 0x0100, 0x0008 }, { 0x0408, 0x01F8, 0x8D1C, 0x0040 } },
	{ { 0x8000, 0x7FFF, 0x0020, 0x0010 }, { 0xFFF0, 0x7FC0, 0x3472, 0x0040 } },
	{ { 0x0050, 0x0050, 0x0001, 0x0001 }, { 0x7FFF, 0x7FFF, 0xD1CB, 0x0040 } },
	{ { 0x0050, 0x0050, 0x0000, 0x0000 }, { 0x0050, 0x0050, 0x472C, 0x0040 } },
	{ { 0xFF00, 0x0010, 0x0008, 0xFFF0 }, { 0x0048, 0x0068, 0x1CB1, 0x0040 } },
	{ { 0x0010, 0xFF00, 0xFFF8, 0x0010 }, { 0x0028, 0xFFF8, 0x72C7, 0x0040 } },
	{ { 0x4000, 0xC000, 0x4000, 0x4000 }, { 0xFF00, 0xFF00, 0xCB1F, 0x0040 } },
	{ { 0x1234, 0x2345, 0x0FED, 0x00AB }, { 0x5098, 0x2F68, 0x2C7C, 0x0040 } },
	{ { 0xEDCB, 0x1111, 0x2222, 0xF000 }, { 0x2456, 0x5567, 0xB1F1, 0x0040 } },
	{ { 0x0000, 0x0000, 0x0100, 0x0200 }, { 0x1211, 0x1011, 0xC7C7, 0x0040 } },
};

static const struct step MAXIMUM_STEPS[STEPS] = {
	{ { 0x0100, 0x0200, 0x0010, 0x0005 }, { 0x0035, 0x000F, 0x0035, 0x0011 } },
	{ { 0x0300, 0x0100, 0x0020, 0x0007 }, { 0x0203, 0x01FD, 0x0127, 0x0203 } },
	{ { 0x7FF0, 0x0000, 0x0100, 0x0008 }, { 0x0408, 0x01F8, 0x0408, 0x0203 } },
	{ { 0x8000, 0x7FFF, 0x0020, 0x0010 }, { 0x000C, 0x7FC0, 0x7FC0, 0x0203 } },
	{ { 0x0050, 0x0050, 0x0001, 0x0001 }, { 0x7FFC, 0x7FFE, 0x7FFE, 0x7FFC } },
	{ { 0x0050, 0x0050, 0x0000, 0x0000 }, { 0x0050, 0x0054, 0x7FFE, 0x7FFC } },
	{ { 0xFF00, 0x0010, 0x0008, 0xFFF0 }, { 0x0048, 0x0064, 0x7FFE, 0x7FFC } },
	{ { 0x0010, 0xFF00, 0xFFF8, 0x0010 }, { 0x001C, 0x0004, 0x7FFE, 0x7FFC } },
	{ { 0x4000, 0xC000, 0x4000, 0x4000 }, { 0x3EFC, 0xBF04, 0x7FFE, 0x7FFC } },
	{ { 0x1234, 0x2345, 0x0FED, 0x00AB }, { 0x5098, 0x2F68, 0x7FFE, 0x7FFC } },
	{ { 0xEDCB, 0x1111, 0x2222, 0xF000 }, { 0x2456, 0x3349, 0x7FFE, 0x7FFC } },
	{ { 0x0000, 0x0000, 0x0100, 0x0200 }, { 0x130D, 0x0F15, 0x7FFE, 0x7FFC } },
};

static void start_unit(uint16_t control, uint16_t ext2, uint16_t ext3) {
	dsp_hw_write_data(TEAK_ACS_CTRL, control);
	dsp_hw_write_data(TEAK_ACS_OUT2_INIT, ext2);
	dsp_hw_write_data(TEAK_ACS_OUT3_INIT, ext3);
	dsp_hw_write_data(TEAK_ACS_METRIC_B, 0x0004);
	dsp_hw_write_data(TEAK_ACS_PATH_A, 0x0020);
	dsp_hw_write_data(TEAK_ACS_PATH_B, 0x0010);
}

static bool run_steps(void) {
	for (uint16_t i = 0; i < STEPS; i++)
		dsp_hw_write(DSP_COMMAND_DLOAD, INPUT_ADDRESS + i * PORTS, DECISION_STEPS[i].input, PORTS);
	if (!test_check("the program ends", dsp_hw_execute_image(DSP_ACS_IMAGE, DONE_INDEX) != NULL))
		return false;
	return dsp_hw_reset();
}

static void test_steps(const char *name, uint16_t control, uint16_t ext2, uint16_t ext3, const struct step *steps) {
	test_category(name);
	if (!dsp_hw_reset())
		return;
	start_unit(control, ext2, ext3);
	if (!run_steps())
		return;
	for (uint16_t i = 0; i < STEPS; i++) {
		uint16_t output[PORTS] = { 0 };
		dsp_hw_read(DSP_COMMAND_DREAD, OUTPUT_ADDRESS + i * PORTS, output, PORTS);
		test_eq_memory("the results of a step", steps[i].output, output, sizeof(output));
	}
}

static void test_disabled(void) {
	static const uint16_t KEPT_OUTPUT[PORTS] = { 0x0020, 0x0020, 0x1234, 0x0040 };
	test_category("Disabled unit");
	if (!dsp_hw_reset())
		return;
	start_unit(TEAK_ACS_CTRL_ENABLE | TEAK_ACS_CTRL_DECISIONS, 0x1234, 0x0040);
	dsp_hw_write_data(TEAK_ACS_CTRL, TEAK_ACS_CTRL_DECISIONS);
	dsp_hw_write_data(TEAK_ACS_PATH_A, 0x0055);
	test_eq_u32("a write does not change a register", 0x0020, dsp_hw_read_data(TEAK_ACS_PATH_A));
	if (!run_steps())
		return;
	for (uint16_t i = 0; i < STEPS; i += STEPS - 1) {
		uint16_t output[PORTS] = { 0 };
		dsp_hw_read(DSP_COMMAND_DREAD, OUTPUT_ADDRESS + i * PORTS, output, PORTS);
		test_eq_memory("a step does not change the results", KEPT_OUTPUT, output, sizeof(output));
	}
}

int main(void) {
	test_start("DSP add-compare-select unit");
	test_steps("Decision history", TEAK_ACS_CTRL_ENABLE | TEAK_ACS_CTRL_DECISIONS, 0x1234, 0x0040, DECISION_STEPS);
	test_steps("Best sums", TEAK_ACS_CTRL_ENABLE, 0x8000, 0x8000, MAXIMUM_STEPS);
	test_disabled();
	return test_finish();
}
