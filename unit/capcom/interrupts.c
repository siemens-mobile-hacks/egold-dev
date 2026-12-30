#include "capcom.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define COMPARE_VALUE 0x20
#define MATCH_US 200
#define EVENT_LEVEL 5
#define PWM_RELOAD 0xF060
#define PWM_COMPARE 0xFC18
#define TIMER_DIVIDER 32
#define PWM_EVENTS 9
#define PWM_TIMEOUT_US 50000
#define TOLERANCE_TICKS 6

enum pwm_event {
	PWM_EVENT_COMPARE,
	PWM_EVENT_OVERFLOW,
};

struct pwm_record {
	enum pwm_event event;
	stopwatch_t time;
	uint16_t output;
};

// The C167 connects the channel 7 of the units to these nodes.
static volatile uint16_t __sfr *const UNUSED_NODES[] = { &ITC_IC23, &ITC_IC55 };

static struct pwm_record records[PWM_EVENTS];
static volatile uint16_t record_count;
static const struct capcom *pwm_capcom;

static void record(enum pwm_event event) {
	if (record_count >= PWM_EVENTS)
		return;
	struct pwm_record *entry = &records[record_count];
	entry->event = event;
	entry->time = stopwatch_get();
	entry->output = *pwm_capcom->output;
	record_count++;
}

__attribute__((interrupt(CAPCOM1_CC0_IRQ))) static void handle_capcom1_compare(void) {
	record(PWM_EVENT_COMPARE);
}

__attribute__((interrupt(CAPCOM1_T0_IRQ))) static void handle_capcom1_overflow(void) {
	record(PWM_EVENT_OVERFLOW);
}

__attribute__((interrupt(CAPCOM2_CC0_IRQ))) static void handle_capcom2_compare(void) {
	record(PWM_EVENT_COMPARE);
}

__attribute__((interrupt(CAPCOM2_T0_IRQ))) static void handle_capcom2_overflow(void) {
	record(PWM_EVENT_OVERFLOW);
}

static uint16_t count_requests(void) {
	uint16_t count = 0;
	for (unsigned int unit = 0; unit < ARRAY_SIZE(CAPCOMS); unit++) {
		for (uint16_t timer = 0; timer < CAPCOM_TIMERS; timer++)
			count += (*CAPCOMS[unit].timer_irqs[timer] & ITC_IC_IR) != 0;
		for (uint16_t channel = 0; channel < CAPCOM_CHANNEL_IRQS; channel++)
			count += (*CAPCOMS[unit].channel_irqs[channel] & ITC_IC_IR) != 0;
	}
	return count;
}

static void test_timer_nodes(const struct capcom *capcom) {
	for (uint16_t timer = 0; timer < CAPCOM_TIMERS; timer++) {
		capcom_reset(capcom);
		*capcom->timers[timer] = 0xFFF0;
		*capcom->timer_control = CAPCOM1_T01CON_T0R << (timer * CAPCOM1_T01CON_T1I_SHIFT);
		test_delay_us(MATCH_US);
		*capcom->timer_control = 0;
		printf("# T%u\n", timer);
		test_check("the overflow uses the node of the timer", (*capcom->timer_irqs[timer] & ITC_IC_IR) != 0);
		test_eq_u32("no other node of the units has a request", 1, count_requests());
	}
}

static void run_to_match(const struct capcom *capcom, uint16_t channel) {
	capcom_reset(capcom);
	capcom->channels[channel] = COMPARE_VALUE;
	capcom_set_mode(capcom, channel, CAPCOM1_CCM0_MOD0_MODE1);
	*capcom->timer_control = CAPCOM1_T01CON_T0R;
	test_delay_us(MATCH_US);
	*capcom->timer_control = 0;
}

static void test_channel_nodes(const struct capcom *capcom) {
	for (uint16_t channel = 0; channel < CAPCOM_CHANNEL_IRQS; channel++) {
		run_to_match(capcom, channel);
		printf("# CC%u\n", channel);
		test_eq_u32("the match toggles only its output", BIT(channel), *capcom->output);
		test_check("the match uses the node of the channel", (*capcom->channel_irqs[channel] & ITC_IC_IR) != 0);
		test_eq_u32("no other node of the units has a request", 1, count_requests());
	}
}

static void test_channel_without_node(const struct capcom *capcom, volatile uint16_t __sfr *unused_node) {
	*unused_node = 0;
	run_to_match(capcom, CAPCOM_CHANNELS - 1);
	test_eq_u32("the match of the last channel toggles its output", BIT(CAPCOM_CHANNELS - 1), *capcom->output);
	test_eq_u32("the last channel has no node", 0, count_requests() + (*unused_node & ITC_IC_IR));
}

static bool is_near(stopwatch_t ticks, uint32_t timer_ticks) {
	uint32_t expected = timer_ticks * TIMER_DIVIDER / STOPWATCH_DIVIDER;
	return test_in_range(ticks, expected - TOLERANCE_TICKS, expected + TOLERANCE_TICKS);
}

static void test_pwm(const struct capcom *capcom) {
	capcom_reset(capcom);
	pwm_capcom = capcom;
	record_count = 0;
	*capcom->timers[0] = PWM_RELOAD;
	*capcom->reloads[0] = PWM_RELOAD;
	capcom->channels[0] = PWM_COMPARE;
	capcom_set_mode(capcom, 0, CAPCOM1_CCM0_MOD0_MODE3);
	*capcom->timer_irqs[0] = ITC_IC_IE | (EVENT_LEVEL << ITC_IC_ILVL_SHIFT);
	*capcom->channel_irqs[0] = ITC_IC_IE | (EVENT_LEVEL << ITC_IC_ILVL_SHIFT) | 1;
	CORE_PSW |= CORE_PSW_IEN;
	stopwatch_t start = stopwatch_get();
	*capcom->timer_control = CAPCOM1_T01CON_T0R;
	while (record_count < PWM_EVENTS && stopwatch_elapsed_us(start) < PWM_TIMEOUT_US)
		;
	CORE_PSW &= ~CORE_PSW_IEN;
	capcom_reset(capcom);

	if (!test_eq_u32("the handlers get all events", PWM_EVENTS, record_count))
		return;
	bool alternates = true;
	bool has_levels = true;
	bool has_durations = true;
	for (uint16_t index = 0; index < PWM_EVENTS; index++) {
		bool is_compare = index % 2 == 0;
		if (records[index].event != (is_compare ? PWM_EVENT_COMPARE : PWM_EVENT_OVERFLOW))
			alternates = false;
		if (records[index].output != (is_compare ? CAPCOM1_OUT_O0 : 0))
			has_levels = false;
		if (index == 0)
			continue;
		stopwatch_t elapsed = records[index].time - records[index - 1].time;
		printf("# %s for %u ticks of T6\n", is_compare ? "low" : "high", elapsed);
		if (!is_near(elapsed, is_compare ? PWM_COMPARE - PWM_RELOAD : 0x10000 - PWM_COMPARE))
			has_durations = false;
	}
	test_check("the compare and the overflow take turns", alternates);
	test_check("the output is high from the compare to the overflow", has_levels);
	test_check("the compare value sets the duty", has_durations);
}

int main(void) {
	test_start("CAPCOM interrupts");
	irq_set_handler(CAPCOM1_CC0_IRQ, handle_capcom1_compare);
	irq_set_handler(CAPCOM1_T0_IRQ, handle_capcom1_overflow);
	irq_set_handler(CAPCOM2_CC0_IRQ, handle_capcom2_compare);
	irq_set_handler(CAPCOM2_T0_IRQ, handle_capcom2_overflow);
	for (unsigned int unit = 0; unit < ARRAY_SIZE(CAPCOMS); unit++) {
		const struct capcom *capcom = &CAPCOMS[unit];
		test_category(capcom->name);
		test_timer_nodes(capcom);
		test_channel_nodes(capcom);
		test_channel_without_node(capcom, UNUSED_NODES[unit]);
		test_pwm(capcom);
	}
	return test_finish();
}
