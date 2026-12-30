#include "capcom.h"
#include "printf.h"
#include "test.h"

#define EVENT_TIMEOUT_MS 100
#define NO_EVENT_US 1000
// The unit compares once in 32 clocks of 26 MHz, so a write of the timer has an effect later.
#define COMPARISON_US 5
#define RUN_T0 CAPCOM1_T01CON_T0R
#define RUN_T1 CAPCOM1_T01CON_T1R
#define RUN_T0_SLOWLY (CAPCOM1_T01CON_T0R | (7 << CAPCOM1_T01CON_T0I_SHIFT))
#define PAIRED_CHANNEL 4
#define SHORT_PERIOD_RELOAD 0xE000

struct pair_case {
	const char *name;
	uint16_t control;
	uint16_t first_mode;
	bool is_high_after_first;
	bool is_high_after_second;
};

static const struct pair_case PAIR_CASES[] = {
	{ "modes 1 and 0 make a pair", CAPCOM1_DRM_DR0M_CON, CAPCOM1_CCM0_MOD0_MODE1, true, false },
	{ "modes 0 and 0 make no pair", CAPCOM1_DRM_DR0M_CON, CAPCOM1_CCM0_MOD0_MODE0, false, false },
	{ "DIS turns the pair off", CAPCOM1_DRM_DR0M_DIS, CAPCOM1_CCM0_MOD0_MODE1, true, true },
	{ "EN makes a pair of modes 0 and 0", CAPCOM1_DRM_DR0M_EN, CAPCOM1_CCM0_MOD0_MODE0, true, false },
};

static bool wait_for_match(const struct capcom *capcom, uint16_t channel) {
	return test_wait_for_flag(capcom->channel_irqs[channel], ITC_IC_IR, EVENT_TIMEOUT_MS);
}

static bool has_request(const struct capcom *capcom, uint16_t channel) {
	return (*capcom->channel_irqs[channel] & ITC_IC_IR) != 0;
}

static bool wait_for_count(const struct capcom *capcom, uint16_t value) {
	stopwatch_t start = stopwatch_get();
	while (*capcom->timers[0] < value && stopwatch_elapsed_us(start) < EVENT_TIMEOUT_MS * 1000UL)
		wdt_serve();
	return *capcom->timers[0] >= value;
}

static void test_repeated_matches(const struct capcom *capcom, uint16_t mode, bool toggles_output) {
	capcom_reset(capcom);
	capcom->channels[0] = 0x100;
	capcom_set_mode(capcom, 0, mode);
	*capcom->timer_control = RUN_T0;
	bool has_first = wait_for_match(capcom, 0);
	uint16_t first_output = *capcom->output;
	*capcom->channel_irqs[0] = 0;
	capcom->channels[0] = 0x1000;
	bool has_second = wait_for_match(capcom, 0);
	uint16_t count = *capcom->timers[0];
	*capcom->timer_control = 0;
	test_check("a new value matches in the same period",
		has_first && has_second && test_in_range(count, 0x1000, 0x1100));
	test_eq_u32("the output after the first match", toggles_output ? CAPCOM1_OUT_O0 : 0, first_output);
	test_eq_u32("the output after the second match", 0, *capcom->output);
}

static void test_single_match_in_period(const struct capcom *capcom, uint16_t mode, bool drives_output) {
	capcom_reset(capcom);
	*capcom->reloads[0] = SHORT_PERIOD_RELOAD;
	*capcom->timers[0] = SHORT_PERIOD_RELOAD;
	capcom->channels[0] = SHORT_PERIOD_RELOAD + 0x100;
	capcom_set_mode(capcom, 0, mode);
	*capcom->timer_control = RUN_T0;
	bool has_first = wait_for_match(capcom, 0);
	uint16_t matched_output = *capcom->output;
	*capcom->channel_irqs[0] = 0;
	capcom->channels[0] = SHORT_PERIOD_RELOAD + 0x800;
	bool has_passed = wait_for_count(capcom, SHORT_PERIOD_RELOAD + 0x900);
	bool is_blocked = !has_request(capcom, 0);
	bool has_overflowed = test_wait_for_flag(capcom->timer_irqs[0], ITC_IC_IR, EVENT_TIMEOUT_MS);
	uint16_t overflow_output = *capcom->output;
	bool has_next = wait_for_match(capcom, 0);
	uint16_t count = *capcom->timers[0];
	*capcom->timer_control = 0;
	test_check("the first match raises the request", has_first);
	test_eq_u32("the output after the match", drives_output ? CAPCOM1_OUT_O0 : 0, matched_output);
	test_check("a second match in the same period is blocked", has_passed && is_blocked);
	test_check("the period ends with an overflow", has_overflowed);
	test_eq_u32("the output after the overflow", 0, overflow_output);
	test_check("the new value matches in the next period",
		has_next && test_in_range(count, SHORT_PERIOD_RELOAD + 0x800, SHORT_PERIOD_RELOAD + 0x900));
}

static void test_compare_equal_to_reload(const struct capcom *capcom) {
	for (uint16_t output = 0; output <= CAPCOM1_OUT_O0; output++) {
		capcom_reset(capcom);
		*capcom->reloads[0] = SHORT_PERIOD_RELOAD;
		*capcom->timers[0] = 0xFF00;
		capcom->channels[0] = SHORT_PERIOD_RELOAD;
		*capcom->output = output;
		capcom_set_mode(capcom, 0, CAPCOM1_CCM0_MOD0_MODE3);
		*capcom->timer_control = RUN_T0;
		bool has_matched = wait_for_match(capcom, 0);
		*capcom->timer_control = 0;
		test_check("a value equal to the reload value matches", has_matched);
		test_eq_u32("the match with the reload value keeps the output", output, *capcom->output);
	}
}

static void test_timer_selection(const struct capcom *capcom) {
	test_category("Timer of a channel");
	capcom_reset(capcom);
	capcom->channels[1] = 0x100;
	capcom_set_mode(capcom, 1, CAPCOM1_CCM0_MOD0_MODE0 | CAPCOM1_CCM0_ACC0_T1);
	*capcom->timer_control = RUN_T0;
	test_delay_us(NO_EVENT_US);
	bool ignores_t0 = *capcom->timers[0] > 0x100 && !has_request(capcom, 1);
	*capcom->timer_control = RUN_T1;
	bool matches_t1 = wait_for_match(capcom, 1);
	*capcom->timer_control = 0;
	test_check("a channel of T1 ignores T0", ignores_t0);
	test_check("a channel of T1 matches T1", matches_t1);
}

// A count and a write of the timer start one comparison. A write of the compare value or of the mode does not.
static void test_software_writes(const struct capcom *capcom) {
	test_category("Values written by software");
	capcom_reset(capcom);
	capcom->channels[0] = 0x100;
	capcom_set_mode(capcom, 0, CAPCOM1_CCM0_MOD0_MODE1);
	for (uint16_t write = 1; write <= 2; write++) {
		*capcom->channel_irqs[0] = 0;
		*capcom->timers[0] = 0x100;
		test_delay_us(COMPARISON_US);
		test_check("a write of the compare value to a stopped timer matches", has_request(capcom, 0));
		test_eq_u32("each write toggles the output", write == 1 ? CAPCOM1_OUT_O0 : 0, *capcom->output);
	}

	*capcom->timers[0] = 0x200;
	test_delay_us(COMPARISON_US);
	*capcom->channel_irqs[0] = 0;
	capcom->channels[0] = 0x200;
	test_delay_us(COMPARISON_US);
	test_check("a compare value equal to a stopped timer does not match", !has_request(capcom, 0));
	*capcom->channel_irqs[0] = 0;
	capcom_set_mode(capcom, 0, 0);
	capcom_set_mode(capcom, 0, CAPCOM1_CCM0_MOD0_MODE1);
	test_delay_us(COMPARISON_US);
	test_check("a new mode does not match an equal value", !has_request(capcom, 0));

	*capcom->timer_control = RUN_T0_SLOWLY;
	uint16_t count = *capcom->timers[0];
	while (*capcom->timers[0] == count)
		;
	test_delay_us(COMPARISON_US);
	*capcom->channel_irqs[0] = 0;
	capcom->channels[0] = count + 1;
	bool has_passed = wait_for_count(capcom, count + 3);
	test_check("a compare value equal to a running timer does not match", has_passed && !has_request(capcom, 0));
	*capcom->channel_irqs[0] = 0;
	capcom->channels[0] = *capcom->timers[0] + 4;
	bool has_matched = wait_for_match(capcom, 0);
	*capcom->timer_control = 0;
	test_check("a later compare value matches", has_matched);
}

static void test_register_pair(const struct capcom *capcom) {
	test_category("Register pair");
	for (unsigned int index = 0; index < ARRAY_SIZE(PAIR_CASES); index++) {
		const struct pair_case *test = &PAIR_CASES[index];
		capcom_reset(capcom);
		*capcom->double_register = test->control;
		capcom->channels[0] = 0x100;
		capcom->channels[PAIRED_CHANNEL] = 0x1000;
		capcom_set_mode(capcom, 0, test->first_mode);
		capcom_set_mode(capcom, PAIRED_CHANNEL, CAPCOM1_CCM0_MOD0_MODE0);
		*capcom->timer_control = RUN_T0;
		bool has_first = wait_for_match(capcom, 0);
		uint16_t first_output = *capcom->output;
		bool has_second = wait_for_match(capcom, PAIRED_CHANNEL);
		*capcom->timer_control = 0;
		printf("# %s\n", test->name);
		test_check("both channels raise their requests", has_first && has_second);
		test_eq_u32("the output after the first match", test->is_high_after_first ? CAPCOM1_OUT_O0 : 0, first_output);
		test_eq_u32("the output after the second match",
			test->is_high_after_second ? CAPCOM1_OUT_O0 : 0, *capcom->output);
	}

	capcom_reset(capcom);
	capcom->channels[0] = 0x100;
	capcom->channels[PAIRED_CHANNEL] = 0x100;
	capcom_set_mode(capcom, 0, CAPCOM1_CCM0_MOD0_MODE1);
	capcom_set_mode(capcom, PAIRED_CHANNEL, CAPCOM1_CCM0_MOD0_MODE0);
	*capcom->timer_control = RUN_T0;
	bool has_both = wait_for_match(capcom, 0) && wait_for_match(capcom, PAIRED_CHANNEL);
	*capcom->timer_control = 0;
	test_check("a simultaneous match raises both requests", has_both);
	test_eq_u32("a simultaneous match toggles the output once", CAPCOM1_OUT_O0, *capcom->output);
}

static void run_single_event(const struct capcom *capcom) {
	*capcom->channel_irqs[0] = 0;
	*capcom->timers[0] = 0;
	*capcom->timer_control = RUN_T0;
	test_delay_us(NO_EVENT_US);
	*capcom->timer_control = 0;
}

static void test_single_event(const struct capcom *capcom) {
	test_category("Single event");
	capcom_reset(capcom);
	capcom->channels[0] = 0x100;
	capcom_set_mode(capcom, 0, CAPCOM1_CCM0_MOD0_MODE1);
	*capcom->single_event_mode = CAPCOM1_SEM_SEM0;
	*capcom->single_event_enable = CAPCOM1_SEE_SEE0;
	run_single_event(capcom);
	test_check("an enabled channel matches", has_request(capcom, 0));
	test_eq_u32("the match toggles the output", CAPCOM1_OUT_O0, *capcom->output);
	test_eq_u32("the match clears the enable bit", 0, *capcom->single_event_enable);

	run_single_event(capcom);
	test_check("the channel does not match again", !has_request(capcom, 0));
	test_eq_u32("the output does not change", CAPCOM1_OUT_O0, *capcom->output);

	*capcom->single_event_enable = CAPCOM1_SEE_SEE0;
	run_single_event(capcom);
	test_check("a new enable bit allows one more match", has_request(capcom, 0));
	test_eq_u32("the next match toggles the output back", 0, *capcom->output);
}

int main(void) {
	test_start("CAPCOM compare modes");
	for (unsigned int unit = 0; unit < ARRAY_SIZE(CAPCOMS); unit++) {
		const struct capcom *capcom = &CAPCOMS[unit];
		test_category(capcom->name);
		test_category("Mode 0");
		test_repeated_matches(capcom, CAPCOM1_CCM0_MOD0_MODE0, false);
		test_category("Mode 1");
		test_repeated_matches(capcom, CAPCOM1_CCM0_MOD0_MODE1, true);
		test_category("Mode 2");
		test_single_match_in_period(capcom, CAPCOM1_CCM0_MOD0_MODE2, false);
		test_category("Mode 3");
		test_single_match_in_period(capcom, CAPCOM1_CCM0_MOD0_MODE3, true);
		test_compare_equal_to_reload(capcom);
		test_timer_selection(capcom);
		test_software_writes(capcom);
		test_register_pair(capcom);
		test_single_event(capcom);
		capcom_reset(capcom);
	}
	return test_finish();
}
