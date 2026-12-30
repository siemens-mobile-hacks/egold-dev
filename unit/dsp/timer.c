#include "dsp/dsp-hw.h"
#include "test.h"

// The clock of the DSP modules is 26 MHz after a reset.
#define TIMER1_DIVIDER 384
#define TIMER2_DIVIDER 96
#define TIMER2_PERIOD 5416
#define MEASURE_US 20000

static uint16_t get_expected_ticks(uint32_t us, uint16_t divider) {
	return us * (CPU_OSC_FREQ / 1000000) / divider;
}

static bool wait_for_interrupt(uint16_t flag, uint16_t timeout_ms) {
	stopwatch_t start = stopwatch_get();
	while (!(dsp_hw_read_data(TEAK_INT_FINT1) & flag)) {
		if (stopwatch_elapsed_us(start) >= timeout_ms * 1000UL)
			return false;
		test_watchdog_reset();
	}
	return true;
}

static void test_timer1(void) {
	test_category("Timer 1");
	dsp_hw_write_data(TEAK_TMR1_INT0, 100);
	dsp_hw_write_data(TEAK_TMR1_INT1, 200);
	dsp_hw_write_data(TEAK_TMR1_CTRL, TEAK_TMR1_CTRL_DT1ENA | TEAK_TMR1_CTRL_RESTART);
	test_delay_us(1000);
	test_eq_u32("a restart needs an enabled clock", 0, dsp_hw_read_data(TEAK_TMR1_CNT));

	dsp_hw_write_data(TEAK_INT_RINT1, UINT16_MAX);
	dsp_hw_write_data(TEAK_TMR1_CTRL, TEAK_TMR1_CTRL_DT1ENA | TEAK_TMR1_CTRL_RESTART);
	stopwatch_t start = stopwatch_get();
	uint16_t first = dsp_hw_read_data(TEAK_TMR1_CNT);
	uint16_t control = dsp_hw_read_data(TEAK_TMR1_CTRL);
	bool has_compare0 = wait_for_interrupt(TEAK_INT_FINT1_TMR10, 10);
	uint16_t flags_at_compare0 = dsp_hw_read_data(TEAK_INT_FINT1);
	bool has_compare1 = wait_for_interrupt(TEAK_INT_FINT1_TMR11, 10);
	test_eq_u32("the timer is active after a restart", TEAK_TMR1_CTRL_DT1ENA | TEAK_TMR1_CTRL_DT1ACT, control);
	test_check("the compare 0 raises its interrupt", has_compare0);
	test_eq_u32("the compare 1 comes later", 0, flags_at_compare0 & TEAK_INT_FINT1_TMR11);
	test_check("the compare 1 raises its interrupt", has_compare1);
	test_check("the timer counts after the compare 1", dsp_hw_read_data(TEAK_TMR1_CNT) >= 200);

	test_delay_us(MEASURE_US);
	uint16_t ticks = dsp_hw_read_data(TEAK_TMR1_CNT) - first;
	uint16_t expected = get_expected_ticks(stopwatch_elapsed_us(start), TIMER1_DIVIDER);
	test_check("the rate is the module clock / 384", test_in_range(ticks, expected - 8, expected + 8));

	test_delay_us(60000);
	test_eq_u32("the timer stops at the last value", 0x0FFF, dsp_hw_read_data(TEAK_TMR1_CNT));
	test_eq_u32("the stopped timer is not active", TEAK_TMR1_CTRL_DT1ENA, dsp_hw_read_data(TEAK_TMR1_CTRL));
}

static void test_timer2(void) {
	test_category("Timer 2");
	dsp_hw_write_data(TEAK_TMR2_CNT, 0x1000);
	test_delay_us(1000);
	test_eq_u32("a stopped timer keeps a written value", 0x1000, dsp_hw_read_data(TEAK_TMR2_CNT));

	dsp_hw_write_data(TEAK_TMR2_CTRL, TEAK_TMR2_CTRL_DT2ACT);
	stopwatch_t start = stopwatch_get();
	uint16_t first = dsp_hw_read_data(TEAK_TMR2_CNT);
	test_delay_us(MEASURE_US);
	uint16_t ticks = dsp_hw_read_data(TEAK_TMR2_CNT) - first;
	uint16_t expected = get_expected_ticks(stopwatch_elapsed_us(start), TIMER2_DIVIDER);
	test_check("the rate is the module clock / 96", test_in_range(ticks, expected - 24, expected + 24));

	dsp_hw_write_data(TEAK_TMR2_CTRL, 0);
	dsp_hw_write_data(TEAK_TMR2_CNT, 0);
	dsp_hw_write_data(TEAK_TMR2_MAX, TIMER2_PERIOD);
	dsp_hw_write_data(TEAK_INT_RINT1, UINT16_MAX);
	dsp_hw_write_data(TEAK_TMR2_CTRL, TEAK_TMR2_CTRL_DT2ACT);
	uint32_t periods[3];
	for (uint16_t i = 0; i < 3; i++) {
		start = stopwatch_get();
		wait_for_interrupt(TEAK_INT_FINT1_TMR2, 40);
		periods[i] = stopwatch_elapsed_us(start);
		dsp_hw_write_data(TEAK_INT_RINT1, TEAK_INT_RINT1_TMR2);
	}
	uint16_t count = dsp_hw_read_data(TEAK_TMR2_CNT);
	dsp_hw_write_data(TEAK_TMR2_CTRL, 0);
	for (uint16_t i = 0; i < 3; i++)
		test_check("the maximum raises the interrupt each 20 ms", test_in_range(periods[i], 19800, 20200));
	test_check("the timer starts again from zero", count < 100);
}

int main(void) {
	test_start("DSP timers");
	if (!dsp_hw_reset())
		return test_finish();
	test_timer1();
	test_timer2();
	return test_finish();
}
