#include "dsp/dsp-hw.h"
#include "dsp/tpu-events.h"
#include "dsp/clock.inc"
#include "dsp/flags.inc"
#include "dsp/idle.inc"
#include "printf.h"
#include "test.h"

#define TIMER_INDEX 0x1FD
#define FLAGS_INDEX 0x1FD
#define TURNS_INDEX 0x1FE
#define TURN_CLOCKS 257
#define TIMER2_DIVIDER 96
#define MEASURE_US 50000
#define TEST_FLAG 0x8000
#define OSC_MHZ (CPU_OSC_FREQ / 1000000)

#define WINDOW_LOOPS 2000
#define TOLERANCE_PERCENT 2

#define BEFORE_IDLE_INDEX 0x1F0
#define AFTER_IDLE_INDEX 0x1F1
#define HANDLER_INDEX 0x1F2

// What the clocks count while the CPU runs a fixed number of loops.
struct window {
	uint16_t turns;
	uint16_t dsp_ticks;
	uint16_t gpt_ticks;
	uint16_t capcom_ticks;
	uint16_t frame_ticks;
};

struct clock_case {
	const char *name;
	uint16_t core_clk;
	uint16_t dsp_ctrl;
	// The clocks in units of 1/6 of the oscillator.
	uint16_t core;
	uint16_t dsp_modules;
	uint16_t modules;
};

// The values of the firmware have MODULE_CLK = DIV2. Only then the PLL locks.
static const struct clock_case CLOCK_CASES[] = {
	{ "Modules at 13 MHz", CGU_CORE_CLK_MODULE_CLK_DIV2, 0, 6, 6, 3 },
	{ "PLL", CGU_CORE_CLK_MODULE_CLK_DIV2 | CGU_CORE_CLK_DSP_PLL, CGU_DSP_CTRL_DIV2, 18, 24, 3 },
	{ "PLL without the divider of the core", CGU_CORE_CLK_MODULE_CLK_DIV2 | CGU_CORE_CLK_DSP_PLL, 0, 24, 24, 3 },
};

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

static struct window measure_window(void) {
	// The window is shorter than a frame.
	while (TPU_TCLT > TPU_FRAME_TICKS / 10) {
	}
	struct window window = {
		.turns = DSP_HW_SHARED[TURNS_INDEX],
		.dsp_ticks = DSP_HW_SHARED[TIMER_INDEX],
		.gpt_ticks = GPT_T6,
		.capcom_ticks = CAPCOM1_T0,
		.frame_ticks = TPU_TCLT,
	};
	for (uint16_t i = 0; i < WINDOW_LOOPS; i++)
		__asm__ volatile("nop");
	window.turns = DSP_HW_SHARED[TURNS_INDEX] - window.turns;
	window.dsp_ticks = DSP_HW_SHARED[TIMER_INDEX] - window.dsp_ticks;
	window.gpt_ticks = GPT_T6 - window.gpt_ticks;
	window.capcom_ticks = CAPCOM1_T0 - window.capcom_ticks;
	window.frame_ticks = TPU_TCLT - window.frame_ticks;
	return window;
}

static void check_ticks(const char *name, uint16_t ticks, uint16_t oscillator_ticks, uint16_t clock) {
	uint16_t expected = (uint32_t) oscillator_ticks * clock / 6;
	uint16_t tolerance = expected / (100 / TOLERANCE_PERCENT) + 2;
	printf("# %u ticks, expected %u\n", ticks, expected);
	test_check(name, test_in_range(ticks, expected - tolerance, expected + tolerance));
}

// The output waits for the end of a case, because MODULE_CLK changes the rate of the ASC0.
static void test_clock_case(const struct clock_case *item, const struct window *oscillator) {
	uint16_t saved_core_clk = CGU_CORE_CLK;
	uint16_t saved_dsp_ctrl = CGU_DSP_CTRL;
	// The PLL needs time to lock to the new input before the DSP uses it.
	CGU_CORE_CLK = saved_core_clk & ~CGU_CORE_CLK_MODULE_CLK;
	CGU_DSP_CTRL = saved_dsp_ctrl | item->dsp_ctrl;
	test_delay_us(1000);
	CGU_CORE_CLK |= item->core_clk;
	test_delay_us(1000);
	struct window window = measure_window();
	CGU_CORE_CLK &= ~CGU_CORE_CLK_DSP_PLL;
	CGU_CORE_CLK = saved_core_clk;
	CGU_DSP_CTRL = saved_dsp_ctrl;
	test_delay_us(1000);

	test_category(item->name);
	check_ticks("the clock of the DSP core", window.turns, oscillator->turns, item->core);
	check_ticks("the clock of the DSP modules", window.dsp_ticks, oscillator->dsp_ticks, item->dsp_modules);
	check_ticks("the clock of the GPT", window.gpt_ticks, oscillator->gpt_ticks, item->modules);
	check_ticks("the clock of the CAPCOM", window.capcom_ticks, oscillator->capcom_ticks, item->modules);
	check_ticks("the clock of the GSM timer", window.frame_ticks, oscillator->frame_ticks, item->modules);
}

static void test_sources(void) {
	test_category("Clock sources");
	if (!dsp_hw_reset())
		return;
	if (!test_check("the program starts", dsp_hw_run_image(DSP_CLOCK_IMAGE) != NULL))
		return;
	tpu_init();
	if (!test_check("the GSM timer starts", tpu_start_frame(NULL, 0)))
		return;
	CGU_CORE_CLK |= CGU_CORE_CLK_PLL_ENABLE;
	CAPCOM1_T01CON = CAPCOM1_T01CON_T0R;
	struct window oscillator = measure_window();
	for (uint16_t i = 0; i < ARRAY_SIZE(CLOCK_CASES); i++)
		test_clock_case(&CLOCK_CASES[i], &oscillator);
	CAPCOM1_T01CON = 0;
	tpu_stop();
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

static uint16_t count_turns_with_flags(uint16_t flags) {
	DSP_HW_SHARED[FLAGS_INDEX] = flags;
	test_delay_us(1000);
	uint16_t first_turn = DSP_HW_SHARED[TURNS_INDEX];
	test_delay_us(MEASURE_US);
	return DSP_HW_SHARED[TURNS_INDEX] - first_turn;
}

static void test_unread_flags(void) {
	test_category("Flags that the MCU does not read");
	if (!dsp_hw_reset())
		return;
	if (!test_check("the program starts", dsp_hw_run_image(DSP_FLAGS_IMAGE) != NULL))
		return;
	uint16_t quiet = count_turns_with_flags(0);
	uint16_t flagged = count_turns_with_flags(TEST_FLAG);
	test_check("the program runs", quiet > 100);
	test_check("a flag does not slow the program", test_in_range(flagged, quiet - quiet / 100, quiet + quiet / 100));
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
	test_sources();
	test_request();
	test_unread_flags();
	test_idle();
	return test_finish();
}
