#include "capcom.h"
#include "printf.h"
#include "test.h"

#define WINDOW_US 10000
#define TOLERANCE_PERCENT 2
#define UNIT_DIVIDER 8
#define DEFAULT_CLOCK_DIVIDER 4
#define PRESCALERS 8
#define SLOWEST_PRESCALER 7
#define RELOAD_TICKS 1000
#define OVERFLOW_TIMEOUT_MS 100
#define RESTARTS 100
#define FIRST_PATTERN(unit) (0x1234 + (unit) * 0x4000)

struct clock_source {
	const char *name;
	uint16_t selection;
	uint16_t divider;
};

static const struct clock_source CLOCK_SOURCES[] = {
	{ "26 MHz / 4", CGU_MOD_CLK_CAPCOM_DIV4, 4 },
	{ "26 MHz / 2", CGU_MOD_CLK_CAPCOM_DIV2, 2 },
	{ "26 MHz, value 2", CGU_MOD_CLK_CAPCOM_DIV1_10, 1 },
	{ "26 MHz, value 3", CGU_MOD_CLK_CAPCOM_DIV1_11, 1 },
};

static uint16_t timer_control(uint16_t timer, uint16_t control) {
	return control << (timer * CAPCOM1_T01CON_T1I_SHIFT);
}

static uint32_t expected_ticks(uint16_t clock_divider, uint16_t prescaler) {
	uint32_t clocks = (uint32_t) WINDOW_US * (CPU_OSC_FREQ / 1000000);
	return (clocks / clock_divider / UNIT_DIVIDER) >> prescaler;
}

static bool is_close(uint32_t actual, uint32_t expected) {
	uint32_t tolerance = expected * TOLERANCE_PERCENT / 100 + 1;
	return test_in_range(actual, expected - tolerance, expected + tolerance);
}

static void run_for_window(const struct capcom *capcom, uint16_t control) {
	stopwatch_t start = stopwatch_get();
	*capcom->timer_control = control;
	while (stopwatch_elapsed_us(start) < WINDOW_US)
		;
	*capcom->timer_control = 0;
}

static void test_storage(void) {
	test_category("Independent registers");
	for (unsigned int unit = 0; unit < ARRAY_SIZE(CAPCOMS); unit++) {
		const struct capcom *capcom = &CAPCOMS[unit];
		uint16_t pattern = FIRST_PATTERN(unit);
		for (uint16_t timer = 0; timer < CAPCOM_TIMERS; timer++) {
			*capcom->timers[timer] = pattern + timer;
			*capcom->reloads[timer] = pattern + 0x100 + timer;
		}
		for (uint16_t channel = 0; channel < CAPCOM_CHANNELS; channel++)
			capcom->channels[channel] = pattern + 0x200 + channel;
	}
	for (unsigned int unit = 0; unit < ARRAY_SIZE(CAPCOMS); unit++) {
		const struct capcom *capcom = &CAPCOMS[unit];
		uint16_t pattern = FIRST_PATTERN(unit);
		bool keeps_timers = true;
		bool keeps_channels = true;
		for (uint16_t timer = 0; timer < CAPCOM_TIMERS; timer++) {
			if (*capcom->timers[timer] != pattern + timer || *capcom->reloads[timer] != pattern + 0x100 + timer)
				keeps_timers = false;
		}
		for (uint16_t channel = 0; channel < CAPCOM_CHANNELS; channel++) {
			if (capcom->channels[channel] != pattern + 0x200 + channel)
				keeps_channels = false;
		}
		printf("# %s\n", capcom->name);
		test_check("stopped timers and reload registers keep 16 bits", keeps_timers);
		test_check("channels without a mode keep 16 bits", keeps_channels);
		capcom_reset(capcom);
	}
}

static void test_prescalers(const struct capcom *capcom, uint16_t timer) {
	uint16_t other = 1 - timer;
	for (uint16_t prescaler = 0; prescaler < PRESCALERS; prescaler++) {
		capcom_reset(capcom);
		run_for_window(capcom, timer_control(timer, CAPCOM1_T01CON_T0R | prescaler));
		uint32_t expected = expected_ticks(DEFAULT_CLOCK_DIVIDER, prescaler);
		uint16_t count = *capcom->timers[timer];
		printf("# T%u, prescaler %u: %u ticks, expected %lu\n", timer, prescaler, count, expected);
		test_check("the prescaler sets the rate", is_close(count, expected));
		test_check_invariant("the other timer stands", *capcom->timers[other] == 0);
	}
}

static void test_independent_prescalers(const struct capcom *capcom) {
	capcom_reset(capcom);
	run_for_window(capcom, timer_control(0, CAPCOM1_T01CON_T0R | 1) | timer_control(1, CAPCOM1_T01CON_T0R | 4));
	test_check("both timers run with their own prescalers",
		is_close(*capcom->timers[0], expected_ticks(DEFAULT_CLOCK_DIVIDER, 1)) &&
		is_close(*capcom->timers[1], expected_ticks(DEFAULT_CLOCK_DIVIDER, 4)));
}

static void test_overflow(const struct capcom *capcom, uint16_t timer) {
	capcom_reset(capcom);
	*capcom->reloads[timer] = 0x8000;
	*capcom->timers[timer] = 0xFFF0;
	*capcom->timer_control = timer_control(timer, CAPCOM1_T01CON_T0R);
	bool has_overflowed = test_wait_for_flag(capcom->timer_irqs[timer], ITC_IC_IR, OVERFLOW_TIMEOUT_MS);
	*capcom->timer_control = 0;
	uint16_t count = *capcom->timers[timer];
	printf("# T%u after the overflow: %04X\n", timer, count);
	test_check("an overflow raises the request", has_overflowed);
	test_check("the timer continues from the reload value", test_in_range(count, 0x8000, 0x8100));
}

static void test_t6_input(const struct capcom *capcom, bool counts_down) {
	capcom_reset(capcom);
	uint16_t reload = counts_down ? RELOAD_TICKS : -RELOAD_TICKS;
	GPT_T6CON = 0;
	GPT_CAPREL = reload;
	GPT_T6 = reload;
	uint32_t start_us = wdt_get_elapsed_us();
	*capcom->timer_control = timer_control(0, CAPCOM1_T01CON_T0R | CAPCOM1_T01CON_T0M_COUNTER) |
		timer_control(1, CAPCOM1_T01CON_T0R | CAPCOM1_T01CON_T0M_COUNTER);
	GPT_T6CON = GPT_T6CON_BPS2_DIV4 | GPT_T6CON_T6R | GPT_T6CON_T6SR | (counts_down ? GPT_T6CON_T6UD : 0);
	while (wdt_get_elapsed_us() - start_us < WINDOW_US)
		;
	GPT_T6CON = 0;
	*capcom->timer_control = 0;
	stopwatch_init();

	uint32_t expected = (uint32_t) WINDOW_US * (CPU_OSC_FREQ / 1000000) / 4 / RELOAD_TICKS;
	printf("# T0 %u, T1 %u, expected %lu\n", *capcom->timers[0], *capcom->timers[1], expected);
	test_check(counts_down ? "T0 counts the underflows of T6" : "T0 counts the overflows of T6",
		is_close(*capcom->timers[0], expected));
	test_eq_u32("T1 counts the same events", *capcom->timers[0], *capcom->timers[1]);
}

static void test_free_running_prescaler(const struct capcom *capcom) {
	capcom_reset(capcom);
	for (unsigned int index = 0; index < RESTARTS; index++) {
		*capcom->timer_control = CAPCOM1_T01CON_T0R | SLOWEST_PRESCALER;
		test_delay_us(5);
		*capcom->timer_control = 0;
		test_delay_us(5);
	}
	printf("# %u runs shorter than a tick: %u ticks\n", RESTARTS, *capcom->timers[0]);
	test_check("a stop does not reset the prescaler", *capcom->timers[0] != 0);
}

static void test_clock_sources(void) {
	test_category("Clock of the units");
	uint16_t saved = CGU_MOD_CLK;
	for (unsigned int index = 0; index < ARRAY_SIZE(CLOCK_SOURCES); index++) {
		const struct clock_source *source = &CLOCK_SOURCES[index];
		CGU_MOD_CLK = (saved & ~CGU_MOD_CLK_CAPCOM) | source->selection;
		for (unsigned int unit = 0; unit < ARRAY_SIZE(CAPCOMS); unit++) {
			const struct capcom *capcom = &CAPCOMS[unit];
			capcom_reset(capcom);
			run_for_window(capcom, CAPCOM1_T01CON_T0R);
			uint32_t expected = expected_ticks(source->divider, 0);
			printf("# %s, %s: %u ticks, expected %lu\n", capcom->name, source->name, *capcom->timers[0], expected);
			test_check("the CGU selects the clock", is_close(*capcom->timers[0], expected));
		}
	}
	CGU_MOD_CLK = saved;
}

int main(void) {
	test_start("CAPCOM timers");
	test_storage();
	for (unsigned int unit = 0; unit < ARRAY_SIZE(CAPCOMS); unit++) {
		const struct capcom *capcom = &CAPCOMS[unit];
		test_category(capcom->name);
		for (uint16_t timer = 0; timer < CAPCOM_TIMERS; timer++) {
			test_prescalers(capcom, timer);
			test_overflow(capcom, timer);
		}
		test_independent_prescalers(capcom);
		test_t6_input(capcom, false);
		test_t6_input(capcom, true);
		test_free_running_prescaler(capcom);
		capcom_reset(capcom);
	}
	test_clock_sources();
	return test_finish();
}
