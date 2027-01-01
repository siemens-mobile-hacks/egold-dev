#include "dsp/dsp-hw.h"
#include "test.h"

// The module clock is 26 MHz after a reset.
#define SAMPLE_CLOCKS 13056
#define SAMPLES 16
#define SAMPLES_US ((uint32_t) SAMPLES * SAMPLE_CLOCKS / (CPU_OSC_FREQ / 1000000))
#define TOLERANCE_US 150
#define TIMEOUT_US 2000

static bool wait_for_sample(void) {
	stopwatch_t start = stopwatch_get();
	while (!(dsp_hw_read_data(TEAK_INT_FINT1) & TEAK_INT_FINT1_AFE)) {
		if (stopwatch_elapsed_us(start) > TIMEOUT_US)
			return false;
	}
	dsp_hw_write_data(TEAK_INT_RINT1, TEAK_INT_RINT1_AFE);
	return true;
}

static bool wait_for_new_sample(void) {
	dsp_hw_write_data(TEAK_INT_RINT1, TEAK_INT_RINT1_AFE);
	return wait_for_sample();
}

static void test_period(void) {
	wait_for_new_sample();
	stopwatch_t start = stopwatch_get();
	for (uint16_t i = 0; i < SAMPLES; i++)
		wait_for_sample();
	uint32_t elapsed = stopwatch_elapsed_us(start);
	test_check("the period of the samples",
		test_in_range(elapsed, SAMPLES_US - TOLERANCE_US, SAMPLES_US + TOLERANCE_US));
}

int main(void) {
	test_start("DSP voice input");
	if (!dsp_hw_reset())
		return test_finish();
	dsp_hw_write_data(TEAK_AFE_CTRL, 0);
	test_check("no samples without the clock", !wait_for_new_sample());
	CGU_CLK_REQ |= CGU_CLK_REQ_AFE;
	test_check("the clock starts the samples", wait_for_new_sample());
	test_period();
	dsp_hw_write_data(TEAK_AFE_CTRL, TEAK_AFE_CTRL_STOP);
	test_check("the stop bit stops the samples", !wait_for_new_sample());
	dsp_hw_write_data(TEAK_AFE_CTRL, 0);
	test_check("the samples start again", wait_for_new_sample());
	CGU_CLK_REQ &= ~CGU_CLK_REQ_AFE;
	return test_finish();
}
