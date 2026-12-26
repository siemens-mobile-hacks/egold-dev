#include "irq.h"
#include "printf.h"
#include "test.h"

#define WINDOW_US 10000
#define TOLERANCE_PERCENT 2
#define COUNTER_INPUT_T6OTL_BOTH_EDGES 7
#define RELOAD_TICKS 1000
#define SLOWEST_PRESCALER 7
#define RELOAD_T3OTL_BOTH_EDGES 7
#define T3_DIVIDER 8

struct timer {
	const char *name;
	volatile uint16_t __sfr *counter;
	volatile uint16_t __sfr *control;
	volatile uint16_t __sfr *interrupt;
	volatile uint16_t *interrupt_count;
	uint32_t input_hz;
};

static volatile uint16_t t2_interrupt_count;
static volatile uint16_t t4_interrupt_count;
static volatile uint16_t t5_interrupt_count;
static volatile uint16_t t6_interrupt_count;

__attribute__((interrupt(GPT_T2_IRQ))) static void handle_t2(void) {
	t2_interrupt_count++;
}

__attribute__((interrupt(GPT_T4_IRQ))) static void handle_t4(void) {
	t4_interrupt_count++;
}

__attribute__((interrupt(GPT_T5_IRQ))) static void handle_t5(void) {
	t5_interrupt_count++;
}

__attribute__((interrupt(GPT_T6_IRQ))) static void handle_t6(void) {
	t6_interrupt_count++;
}

// The control registers of the timers have the same fields T2I, T2M, T2R and T2UD.
static const struct timer TIMERS[] = {
	{ "T2", &GPT_T2, &GPT_T2CON, &IRQ_CONTROL(GPT_T2_IRQ), &t2_interrupt_count, CPU_OSC_FREQ / 8 },
	{ "T4", &GPT_T4, &GPT_T4CON, &IRQ_CONTROL(GPT_T4_IRQ), &t4_interrupt_count, CPU_OSC_FREQ / 8 },
	{ "T5", &GPT_T5, &GPT_T5CON, &IRQ_CONTROL(GPT_T5_IRQ), &t5_interrupt_count, CPU_OSC_FREQ / 4 },
};

static const uint16_t PRESCALERS[] = { 2, SLOWEST_PRESCALER };

static bool is_close(uint32_t actual, uint32_t expected) {
	uint32_t tolerance = expected * TOLERANCE_PERCENT / 100 + 1;
	return test_in_range(actual, expected - tolerance, expected + tolerance);
}

static uint16_t run_for_window(const struct timer *timer, uint16_t control) {
	*timer->control = 0;
	*timer->counter = 0;
	stopwatch_t start = stopwatch_get();
	*timer->control = control | GPT_T2CON_T2R;
	while (stopwatch_elapsed_us(start) < WINDOW_US)
		;
	*timer->control = control;
	return *timer->counter;
}

static void test_counting(const struct timer *timer) {
	test_category(timer->name);
	for (unsigned int index = 0; index < ARRAY_SIZE(PRESCALERS); index++) {
		uint16_t prescaler = PRESCALERS[index];
		uint32_t expected = (timer->input_hz >> prescaler) / (1000000 / WINDOW_US);
		uint16_t up = run_for_window(timer, prescaler);
		uint16_t down = -run_for_window(timer, prescaler | GPT_T2CON_T2UD);
		printf("# prescaler %u: up %u, down %u, expected %lu\n", prescaler, up, down, expected);
		test_check("counts up at the rate of the prescaler", is_close(up, expected));
		test_check("counts down at the same rate", is_close(down, expected));
	}

	uint16_t stopped = *timer->counter;
	test_delay_us(1000);
	test_eq_u32("a stopped timer keeps its value", stopped, *timer->counter);
}

static void test_overflow(const struct timer *timer) {
	*timer->interrupt = 0;
	run_for_window(timer, SLOWEST_PRESCALER);
	test_check("no request without an overflow", !(*timer->interrupt & ITC_IC_IR));

	*timer->control = 0;
	*timer->interrupt = 0;
	*timer->counter = 0xFFF0;
	*timer->control = SLOWEST_PRESCALER | GPT_T2CON_T2R;
	bool has_overflowed = test_wait_for_flag(timer->interrupt, ITC_IC_IR, 100);
	*timer->control = 0;
	test_check("an overflow raises the request", has_overflowed);
	test_check("the timer continues from zero", *timer->counter < 0x10);

	*timer->interrupt = 0;
	*timer->counter = 0x10;
	*timer->control = SLOWEST_PRESCALER | GPT_T2CON_T2R | GPT_T2CON_T2UD;
	bool has_underflowed = test_wait_for_flag(timer->interrupt, ITC_IC_IR, 100);
	*timer->control = 0;
	test_check("an underflow raises the request", has_underflowed);
	test_check("the timer continues from FFFF", *timer->counter > 0xFFF0);

	*timer->interrupt_count = 0;
	*timer->interrupt = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	*timer->counter = 0xFFF0;
	CORE_PSW |= CORE_PSW_IEN;
	*timer->control = SLOWEST_PRESCALER | GPT_T2CON_T2R;
	test_delay_us(20000);
	*timer->control = 0;
	CORE_PSW &= ~CORE_PSW_IEN;
	*timer->interrupt = 0;
	test_eq_u32("the vector of the timer is called once", 1, *timer->interrupt_count);
}

static void test_t6(void) {
	test_category("T6 and CAPREL");
	uint32_t start_us = wdt_get_elapsed_us();
	stopwatch_t start = stopwatch_get();
	while (wdt_get_elapsed_us() - start_us < 50000)
		;
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	printf("# 50 ms of T3 are %lu us of T6\n", elapsed_us);
	test_check("T3 and T6 have the same clock", is_close(elapsed_us, 50000));

	GPT_T6CON = 0;
	GPT_CAPREL = -RELOAD_TICKS;
	GPT_T6 = -RELOAD_TICKS;
	GPT_T5CON = 0;
	GPT_T5 = 0;
	GPT_T5CON = GPT_T5CON_T5M_COUNTER | COUNTER_INPUT_T6OTL_BOTH_EDGES | GPT_T5CON_T5R;
	t6_interrupt_count = 0;
	IRQ_CONTROL(GPT_T6_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	start_us = wdt_get_elapsed_us();
	GPT_T6CON = STOPWATCH_CONTROL | GPT_T6CON_T6SR;
	while (wdt_get_elapsed_us() - start_us < 50000)
		;
	GPT_T6CON = 0;
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(GPT_T6_IRQ) = 0;
	GPT_T5CON = 0;
	uint16_t cascaded = GPT_T5;
	uint16_t reloaded = GPT_T6;
	stopwatch_init();

	uint32_t expected = 50000UL * (CPU_OSC_FREQ / 1000000) / STOPWATCH_DIVIDER / RELOAD_TICKS;
	printf("# T6 interrupts %u, T5 count %u, expected %lu\n", t6_interrupt_count, cascaded, expected);
	test_check("CAPREL sets the period of T6", test_in_range(t6_interrupt_count, expected - 1, expected + 1));
	test_eq_u32("T5 counts the overflows of T6", t6_interrupt_count, cascaded);
	test_check("T6 stays in the reload range", reloaded >= (uint16_t) -RELOAD_TICKS);
}

static void test_remote_control(void) {
	test_category("Remote control");
	GPT_T4CON = 0;
	GPT_T4 = 0;
	GPT_T4CON = GPT_T4CON_T4RC | SLOWEST_PRESCALER;
	test_delay_us(1000);
	GPT_T4CON = 0;
	test_check("T4 runs with the run bit of T3", GPT_T4 != 0);
}

// T3 is the time base of the external watchdog, so the test puts the borrowed time back.
static void test_t3_reload(void) {
	test_category("Reload of T3");
	uint16_t saved_ticks = GPT_T3;
	GPT_T3CON = 0;
	GPT_T4CON = 0;
	GPT_T4 = -RELOAD_TICKS;
	GPT_T3 = -RELOAD_TICKS;
	t4_interrupt_count = 0;
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	GPT_T4CON = GPT_T4CON_T4M_RELOAD | RELOAD_T3OTL_BOTH_EDGES;
	CORE_PSW |= CORE_PSW_IEN;
	stopwatch_t start = stopwatch_get();
	GPT_T3CON = GPT_T3CON_T3R;
	while (stopwatch_elapsed_us(start) < WINDOW_US)
		;
	GPT_T3CON = 0;
	CORE_PSW &= ~CORE_PSW_IEN;
	uint16_t count = GPT_T3;
	uint16_t reload = GPT_T4;
	GPT_T4CON = 0;
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	GPT_T3 = saved_ticks + WINDOW_US * (CPU_OSC_FREQ / 1000000) / WDT_TIMER_DIVIDER + 1;
	GPT_T3CON = WDT_TIMER_CONTROL;

	uint32_t expected = (uint32_t) WINDOW_US * (CPU_OSC_FREQ / 1000000) / T3_DIVIDER / RELOAD_TICKS;
	printf("# reloads %u, expected %lu\n", t4_interrupt_count, expected);
	test_check("T4 sets the period of T3 and requests on every reload",
		test_in_range(t4_interrupt_count, expected - 1, expected + 1));
	test_check("T3 stays in the reload range", count >= (uint16_t) -RELOAD_TICKS);
	test_eq_u32("T4 keeps the reload value", (uint16_t) -RELOAD_TICKS, reload);
}

int main(void) {
	test_start("General purpose timers");
	irq_set_handler(GPT_T2_IRQ, handle_t2);
	irq_set_handler(GPT_T4_IRQ, handle_t4);
	irq_set_handler(GPT_T5_IRQ, handle_t5);
	irq_set_handler(GPT_T6_IRQ, handle_t6);

	for (unsigned int index = 0; index < ARRAY_SIZE(TIMERS); index++) {
		test_counting(&TIMERS[index]);
		test_overflow(&TIMERS[index]);
	}
	test_t6();
	test_remote_control();
	test_t3_reload();
	return test_finish();
}
