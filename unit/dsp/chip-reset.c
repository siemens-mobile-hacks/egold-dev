#include "dsp/dsp-hw.h"
#include "test.h"

#define RESET_TIMEOUT_US 150000
#define I2S_CTRL_RESET 0x0800

static void service(void) {
	__asm__ volatile("srvwdt");
}

static void test_reset(void) {
	uint16_t control = TEAK_I2S_CTRL_I2SON | TEAK_I2S_CTRL_PERIOD_CLOCKS_3264;
	dsp_hw_write_data(TEAK_I2S_CTRL, control);
	dsp_hw_write_data(TEAK_I2S_DATA0, 0);
	dsp_hw_write_data(TEAK_I2S_CTRL, control | TEAK_I2S_CTRL_I2STXSTART);
	test_expect_restart();
	test_delay_us(1000);
	WDT_WDTCON = WDT_WDTCON_WDTIN;
	service();
	for (uint16_t index = 0; index < 4; index++)
		test_delay_us(RESET_TIMEOUT_US);
	test_check("the overflow resets the chip", false);
}

int main(void) {
	test_start("DSP after a reset of the chip");
	service();
	if (!dsp_hw_reset())
		return test_finish();
	if (!test_is_after_restart()) {
		test_reset();
		return test_finish();
	}

	// A reset of the DSP alone keeps these values, see the test dsp-i2s.
	test_eq_u32("the audio output stops", I2S_CTRL_RESET, dsp_hw_read_data(TEAK_I2S_CTRL));
	test_eq_u32("the positions of the buffer return to 0", 0, dsp_hw_read_data(TEAK_I2S_DATA0));
	return test_finish();
}
