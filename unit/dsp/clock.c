#include "dsp/dsp-hw.h"
#include "dsp/clock.inc"
#include "dsp/idle.inc"
#include "test.h"

#define TIMER_INDEX 0x1FD
#define TURNS_INDEX 0x1FE
#define TURN_CLOCKS 257
#define TIMER2_DIVIDER 96
#define MEASURE_US 50000
#define OSC_MHZ (CPU_OSC_FREQ / 1000000)

#define BEFORE_IDLE_INDEX 0x1F0
#define AFTER_IDLE_INDEX 0x1F1
#define HANDLER_INDEX 0x1F2

static void test_rate(const char *name, uint32_t core_khz, uint32_t module_khz) {
	test_category(name);
	test_delay_us(1000);
	uint16_t first_turn = DSP_HW_SHARED[TURNS_INDEX];
	uint16_t first_tick = DSP_HW_SHARED[TIMER_INDEX];
	stopwatch_t start = stopwatch_get();
	test_delay_us(MEASURE_US);
	uint16_t turns = DSP_HW_SHARED[TURNS_INDEX] - first_turn;
	uint16_t ticks = DSP_HW_SHARED[TIMER_INDEX] - first_tick;
	uint32_t elapsed = stopwatch_elapsed_us(start);

	uint32_t expected_turns = elapsed * (core_khz / 100) / 10 / TURN_CLOCKS;
	uint32_t expected_ticks = elapsed * (module_khz / 100) / 10 / TIMER2_DIVIDER;
	test_check("the clock of the core", test_in_range(turns, expected_turns - 10, expected_turns + 10));
	test_check("the clock of the modules", test_in_range(ticks, expected_ticks - 20, expected_ticks + 20));
}

static void test_divider(void) {
	if (!dsp_hw_reset())
		return;
	if (!test_check("the program starts", dsp_hw_run_image(DSP_CLOCK_IMAGE) != NULL))
		return;
	uint16_t saved_control = CGU_DSP_CTRL;
	CGU_DSP_CTRL = saved_control & ~CGU_DSP_CTRL_DIV2;
	test_rate("Oscillator", OSC_MHZ * 1000UL, OSC_MHZ * 1000UL);
	CGU_DSP_CTRL = saved_control | CGU_DSP_CTRL_DIV2;
	test_rate("Divider of the core", OSC_MHZ * 500UL, OSC_MHZ * 2000UL / 3);
	CGU_DSP_CTRL = saved_control;
}

static uint16_t count_turns(void) {
	uint16_t first_turn = DSP_HW_SHARED[TURNS_INDEX];
	test_delay_us(1000);
	return DSP_HW_SHARED[TURNS_INDEX] - first_turn;
}

static void test_request(void) {
	test_category("Clock request");
	if (!dsp_hw_reset())
		return;
	if (!test_check("the program starts", dsp_hw_run_image(DSP_CLOCK_IMAGE) != NULL))
		return;
	CGU_CLK_REQ &= ~CGU_CLK_REQ_DSP;
	test_eq_u32("the status shows no clock", 0, CGU_CLK_STAT & CGU_CLK_STAT_DSP);
	test_eq_u32("the core stops without the request", 0, count_turns());
	CGU_CLK_REQ |= CGU_CLK_REQ_DSP;
	test_eq_u32("the status shows the clock", CGU_CLK_STAT_DSP, CGU_CLK_STAT & CGU_CLK_STAT_DSP);
	test_check("a new request continues the program", count_turns() > 0);
}

static void send_interrupt(void) {
	INTR_EXT_MCU_DSP_INT_ACK = 2 << INTR_EXT_MCU_DSP_INT_ACK_MCU_TO_DSP_IRQ_SHIFT;
	INTR_EXT_MCU_DSP_INT_ACK = 0;
	test_delay_us(1000);
}

static void test_idle(void) {
	test_category("Stopped core");
	if (!dsp_hw_reset())
		return;
	DSP_HW_SHARED[BEFORE_IDLE_INDEX] = 0;
	DSP_HW_SHARED[AFTER_IDLE_INDEX] = 0;
	DSP_HW_SHARED[HANDLER_INDEX] = 0;
	if (!test_check("the program starts", dsp_hw_run_image(DSP_IDLE_IMAGE) != NULL))
		return;
	test_delay_us(10000);
	test_eq_u32("the core reaches the stop", 1, DSP_HW_SHARED[BEFORE_IDLE_INDEX]);
	test_eq_u32("the core does not run", 0, DSP_HW_SHARED[AFTER_IDLE_INDEX]);
	CGU_CLK_REQ &= ~CGU_CLK_REQ_DSP;
	send_interrupt();
	CGU_CLK_REQ |= CGU_CLK_REQ_DSP;
	test_delay_us(1000);
	test_eq_u32("an interrupt without the clock is lost", 0, DSP_HW_SHARED[AFTER_IDLE_INDEX]);
	send_interrupt();
	test_eq_u32("an interrupt of the MCU starts the core", 1, DSP_HW_SHARED[AFTER_IDLE_INDEX]);
	test_eq_u32("the core takes the interrupt", 1, DSP_HW_SHARED[HANDLER_INDEX]);
}

int main(void) {
	test_start("DSP clock");
	test_divider();
	test_request();
	test_idle();
	return test_finish();
}
