#include "irq.h"
#include "printf.h"
#include "test.h"

#define WINDOW_US 10000
#define TOLERANCE_PERCENT 2
#define COUNTER_INPUT_OTL_RISING_EDGE 5
#define COUNTER_INPUT_OTL_BOTH_EDGES 7
#define RELOAD_TICKS 1000
#define SLOWEST_PRESCALER 7
#define RELOAD_T3OTL_RISING_EDGE 5
#define RELOAD_T3OTL_FALLING_EDGE 6
#define RELOAD_T3OTL_BOTH_EDGES 7
#define CASCADE_US 50000
#define PWM_HIGH_TICKS 1000
#define PWM_LOW_TICKS 3000
#define RESTARTS 100
#define T3_DIVIDER 8
#define T6_FASTEST (GPT_T6CON_BPS2_DIV2 | GPT_T6CON_T6R)
#define T6_TICKS_IN_SLOWEST_TICK 512
#define PHASE_TOLERANCE 16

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

struct block_prescaler {
	uint16_t control;
	uint16_t divider;
};

static const struct block_prescaler GPT1_PRESCALERS[] = {
	{ GPT_T3CON_BPS1_DIV4, 4 },
	{ GPT_T3CON_BPS1_DIV8, 8 },
	{ GPT_T3CON_BPS1_DIV16, 16 },
	{ GPT_T3CON_BPS1_DIV32, 32 },
};

static const struct block_prescaler GPT2_PRESCALERS[] = {
	{ GPT_T6CON_BPS2_DIV2, 2 },
	{ GPT_T6CON_BPS2_DIV4, 4 },
	{ GPT_T6CON_BPS2_DIV8, 8 },
	{ GPT_T6CON_BPS2_DIV16, 16 },
};

static const uint16_t PRESCALERS[] = { 2, SLOWEST_PRESCALER };

static bool is_close(uint32_t actual, uint32_t expected) {
	uint32_t tolerance = expected * TOLERANCE_PERCENT / 100 + 1;
	return test_in_range(actual, expected - tolerance, expected + tolerance);
}

static uint32_t clocks_in_us(uint32_t us) {
	return us * (CPU_OSC_FREQ / 1000000);
}

static void wait_with_t6(uint32_t us) {
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_us(start) < us)
		;
}

static void wait_with_t3(uint32_t us) {
	uint32_t start_us = wdt_get_elapsed_us();
	while (wdt_get_elapsed_us() - start_us < us)
		;
}

// T3 is the time base of the external watchdog, so a test puts the borrowed time back.
static uint16_t t3_borrow(void) {
	GPT_T3CON = 0;
	return GPT_T3;
}

static void t3_return(uint16_t saved_ticks, uint32_t borrowed_us) {
	GPT_T3CON = 0;
	GPT_T3 = saved_ticks + clocks_in_us(borrowed_us) / WDT_TIMER_DIVIDER + 1;
	GPT_T3CON = WDT_TIMER_CONTROL;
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
	GPT_T5CON = GPT_T5CON_T5M_COUNTER | COUNTER_INPUT_OTL_BOTH_EDGES | GPT_T5CON_T5R;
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

	GPT_T6CON = 0;
	GPT_T5CON = 0;
	GPT_T5 = 0;
	GPT_T5CON = GPT_T5CON_T5RC | SLOWEST_PRESCALER;
	wait_with_t3(1000);
	test_eq_u32("T5 stops with the run bit of T6", 0, GPT_T5);
	GPT_T6CON = STOPWATCH_CONTROL;
	wait_with_t3(1000);
	GPT_T5CON = 0;
	test_check("T5 runs with the run bit of T6", GPT_T5 != 0);
	stopwatch_init();
}

static void test_block_prescalers(void) {
	test_category("Block prescalers");
	for (unsigned int index = 0; index < ARRAY_SIZE(GPT1_PRESCALERS); index++) {
		const struct block_prescaler *prescaler = &GPT1_PRESCALERS[index];
		uint16_t saved_ticks = t3_borrow();
		GPT_T3CON = prescaler->control;
		uint16_t count = run_for_window(&TIMERS[1], PRESCALERS[0]);
		t3_return(saved_ticks, WINDOW_US);
		uint32_t expected = clocks_in_us(WINDOW_US) / prescaler->divider >> PRESCALERS[0];
		printf("# BPS1 divider %u: T4 counted %u, expected %lu\n", prescaler->divider, count, expected);
		test_check("BPS1 sets the clock of T4", is_close(count, expected));
	}

	for (unsigned int index = 0; index < ARRAY_SIZE(GPT2_PRESCALERS); index++) {
		const struct block_prescaler *prescaler = &GPT2_PRESCALERS[index];
		uint16_t input = 2 + index;
		GPT_T5CON = 0;
		GPT_T5 = 0;
		GPT_T6CON = prescaler->control;
		GPT_T6 = 0;
		GPT_T5CON = GPT_T5CON_T5R | input;
		GPT_T6CON = prescaler->control | GPT_T6CON_T6R | input;
		wait_with_t3(WINDOW_US);
		GPT_T5CON = 0;
		GPT_T6CON = prescaler->control;
		uint16_t t5_count = GPT_T5;
		uint16_t t6_count = GPT_T6;
		uint32_t expected = clocks_in_us(WINDOW_US) / prescaler->divider >> input;
		printf("# BPS2 divider %u, input %u: T5 %u, T6 %u, expected %lu\n", prescaler->divider, input, t5_count,
			t6_count, expected);
		test_check("BPS2 sets the clock of T5", is_close(t5_count, expected));
		test_check("BPS2 and T6I set the clock of T6", is_close(t6_count, expected));
	}
	stopwatch_init();
}

static uint32_t run_cascade(uint16_t counter_input) {
	uint16_t saved_ticks = t3_borrow();
	GPT_T3 = 0;
	GPT_T4CON = 0;
	GPT_T4 = 0;
	GPT_T3CON = GPT_T3CON_BPS1_DIV4;
	GPT_T4CON = GPT_T4CON_T4M_COUNTER | counter_input | GPT_T4CON_T4R;
	GPT_T3CON = GPT_T3CON_BPS1_DIV4 | GPT_T3CON_T3R;
	wait_with_t6(CASCADE_US);
	GPT_T3CON = GPT_T3CON_BPS1_DIV4;
	uint32_t count = ((uint32_t) GPT_T4 << 16) | GPT_T3;
	GPT_T4CON = 0;
	t3_return(saved_ticks, CASCADE_US);
	return count;
}

static void test_cascade(void) {
	test_category("T3 and T4 in a cascade");
	uint32_t expected = clocks_in_us(CASCADE_US) / 4;
	uint32_t both_edges = run_cascade(COUNTER_INPUT_OTL_BOTH_EDGES);
	uint32_t rising_edge = run_cascade(COUNTER_INPUT_OTL_RISING_EDGE);
	printf("# both edges %08lX, rising edge %08lX, expected %08lX\n", both_edges, rising_edge, expected);
	test_check("both edges of T3OTL make a 32-bit timer", is_close(both_edges, expected));
	test_eq_u32("the rising edge counts every second overflow", 2, rising_edge >> 16);
}

static void test_software_edges(void) {
	test_category("T3OTL written by software");
	uint16_t saved_ticks = t3_borrow();
	GPT_T4CON = 0;
	GPT_T4 = 0;
	GPT_T3CON = 0;
	GPT_T4CON = GPT_T4CON_T4M_COUNTER | COUNTER_INPUT_OTL_BOTH_EDGES | GPT_T4CON_T4R;
	GPT_T3CON = GPT_T3CON_T3OTL;
	test_settle();
	bool is_set = (GPT_T3CON & GPT_T3CON_T3OTL) != 0;
	GPT_T3CON = 0;
	test_settle();
	uint16_t count = GPT_T4;
	GPT_T4CON = 0;
	t3_return(saved_ticks, 0);
	test_check("the latch is writable", is_set);
	test_eq_u32("only overflows of T3 clock T4", 0, count);
}

static void test_t3_reload(void) {
	test_category("Reload of T3");
	uint16_t saved_ticks = t3_borrow();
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
	t3_return(saved_ticks, WINDOW_US);

	uint32_t expected = (uint32_t) WINDOW_US * (CPU_OSC_FREQ / 1000000) / T3_DIVIDER / RELOAD_TICKS;
	printf("# reloads %u, expected %lu\n", t4_interrupt_count, expected);
	test_check("T4 sets the period of T3 and requests on every reload",
		test_in_range(t4_interrupt_count, expected - 1, expected + 1));
	test_check("T3 stays in the reload range", count >= (uint16_t) -RELOAD_TICKS);
	test_eq_u32("T4 keeps the reload value", (uint16_t) -RELOAD_TICKS, reload);
}

static void test_alternate_reload(void) {
	test_category("Reload of T3 from T2 and T4 in turn");
	uint16_t saved_ticks = t3_borrow();
	GPT_T2CON = 0;
	GPT_T4CON = 0;
	GPT_T2 = -PWM_HIGH_TICKS;
	GPT_T4 = -PWM_LOW_TICKS;
	GPT_T3 = -PWM_LOW_TICKS;
	t2_interrupt_count = 0;
	t4_interrupt_count = 0;
	IRQ_CONTROL(GPT_T2_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT) | 1;
	GPT_T2CON = GPT_T2CON_T2M_RELOAD | RELOAD_T3OTL_RISING_EDGE;
	GPT_T4CON = GPT_T4CON_T4M_RELOAD | RELOAD_T3OTL_FALLING_EDGE;
	CORE_PSW |= CORE_PSW_IEN;
	GPT_T3CON = GPT_T3CON_T3R;
	uint16_t high = 0;
	uint16_t samples = 0;
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_us(start) < WINDOW_US) {
		samples++;
		if (GPT_T3CON & GPT_T3CON_T3OTL)
			high++;
	}
	GPT_T3CON = 0;
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(GPT_T2_IRQ) = 0;
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	GPT_T2CON = 0;
	GPT_T4CON = 0;
	t3_return(saved_ticks, WINDOW_US);

	uint32_t periods = clocks_in_us(WINDOW_US) / T3_DIVIDER / (PWM_HIGH_TICKS + PWM_LOW_TICKS);
	uint16_t high_percent = (uint32_t) high * 100 / samples;
	printf("# reloads: T2 %u, T4 %u, expected %lu; T3OTL is high %u%% of the time\n", t2_interrupt_count,
		t4_interrupt_count, periods, high_percent);
	test_check("the rising edge reloads from T2", test_in_range(t2_interrupt_count, periods, periods + 1));
	test_check("the falling edge reloads from T4", test_in_range(t4_interrupt_count, periods, periods + 1));
	test_check("T3OTL has the duty of the two reload values", test_in_range(high_percent, 20, 30));
}

// Returns the overflows of T6 that T5 counted during WINDOW_US.
static uint16_t run_reload(uint16_t reload, uint16_t control) {
	GPT_T6CON = 0;
	GPT_CAPREL = reload;
	GPT_T6 = reload;
	GPT_T5CON = 0;
	GPT_T5 = 0;
	GPT_T5CON = GPT_T5CON_T5M_COUNTER | COUNTER_INPUT_OTL_BOTH_EDGES | GPT_T5CON_T5R;
	GPT_T6CON = control | GPT_T6CON_T6R | GPT_T6CON_T6SR;
	wait_with_t3(WINDOW_US);
	GPT_T6CON = 0;
	GPT_T5CON = 0;
	return GPT_T5;
}

static void test_reload_limits(void) {
	test_category("Limits of the T6 reload");
	uint32_t clocks = clocks_in_us(WINDOW_US);
	uint16_t down = run_reload(RELOAD_TICKS, GPT_T6CON_T6UD);
	uint16_t every_tick = run_reload(0xFFFF, SLOWEST_PRESCALER);
	uint16_t down_from_zero = run_reload(0, SLOWEST_PRESCALER | GPT_T6CON_T6UD);
	uint16_t full_period = run_reload(0, GPT_T6CON_BPS2_DIV2);
	stopwatch_init();
	printf("# down %u, FFFF %u, down from 0 %u, 0 %u\n", down, every_tick, down_from_zero, full_period);
	test_check("an underflow reloads T6", is_close(down, clocks / 4 / RELOAD_TICKS));
	test_check("CAPREL=FFFF overflows on every tick", is_close(every_tick, clocks / 512));
	test_check("CAPREL=0 underflows on every tick", is_close(down_from_zero, clocks / 512));
	test_eq_u32("CAPREL=0 gives the full period", 1, full_period);
}

static void test_running_changes(void) {
	test_category("Changes of a running timer");
	GPT_T4CON = SLOWEST_PRESCALER | GPT_T4CON_T4R;
	GPT_T4 = 0x4000;
	test_delay_us(1000);
	test_check("the timer continues from a written value", test_in_range(GPT_T4, 0x4000 + 20, 0x4000 + 30));

	GPT_T4 = 0;
	stopwatch_t start = stopwatch_get();
	wait_with_t6(5000);
	GPT_T4CON = 2 | GPT_T4CON_T4R;
	while (stopwatch_elapsed_us(start) < WINDOW_US)
		;
	GPT_T4CON = 0;
	uint32_t expected = clocks_in_us(5000) / T3_DIVIDER / 128 + clocks_in_us(5000) / T3_DIVIDER / 4;
	test_check("a new prescaler works at once", is_close(GPT_T4, expected));

	GPT_T4 = 0;
	for (unsigned int index = 0; index < RESTARTS; index++) {
		GPT_T4CON = SLOWEST_PRESCALER | GPT_T4CON_T4R;
		test_delay_us(5);
		GPT_T4CON = SLOWEST_PRESCALER;
		test_delay_us(5);
	}
	printf("# %u runs shorter than a tick: %u ticks\n", RESTARTS, GPT_T4);
	test_check("a stop does not reset the prescaler", GPT_T4 != 0);
	GPT_T4CON = 0;
}

// Returns the time of the next tick within the period of the slowest prescaler.
static uint16_t measure_phase(volatile uint16_t __sfr *counter) {
	uint16_t count = *counter;
	while (*counter == count)
		;
	return GPT_T6 % T6_TICKS_IN_SLOWEST_TICK;
}

static void wait_t6_ticks(uint16_t ticks) {
	uint16_t start = GPT_T6;
	while ((uint16_t) (GPT_T6 - start) < ticks)
		;
}

static void check_phase(const char *name, uint16_t expected, uint16_t phase) {
	uint16_t distance = (phase - expected + PHASE_TOLERANCE) % T6_TICKS_IN_SLOWEST_TICK;
	printf("# the tick comes at %u, expected %u\n", phase, expected);
	test_check(name, distance <= 2 * PHASE_TOLERANCE);
}

static void test_prescaler_phase(void) {
	test_category("Free-running prescaler");
	uint16_t running = SLOWEST_PRESCALER | GPT_T4CON_T4R;
	GPT_T6CON = T6_FASTEST;
	GPT_T4CON = running;
	uint16_t phase = measure_phase(&GPT_T4);

	wait_t6_ticks(100);
	GPT_T4CON = 0;
	wait_t6_ticks(200);
	GPT_T4CON = running;
	uint16_t after_stop = measure_phase(&GPT_T4);

	wait_t6_ticks(150);
	GPT_T4 = 0x1000;
	uint16_t after_write = measure_phase(&GPT_T4);

	GPT_T4CON = GPT_T4CON_T4R;
	wait_t6_ticks(170);
	GPT_T4CON = running;
	uint16_t after_other_divider = measure_phase(&GPT_T4);

	wait_t6_ticks(230);
	GPT_T2CON = SLOWEST_PRESCALER | GPT_T2CON_T2R;
	uint16_t other_timer = measure_phase(&GPT_T2);
	GPT_T2CON = 0;
	GPT_T4CON = 0;
	stopwatch_init();

	check_phase("a stop does not move the ticks", phase, after_stop);
	check_phase("a write of the counter does not move the ticks", phase, after_write);
	check_phase("another divider does not move the ticks", phase, after_other_divider);
	check_phase("T2 counts at the same moments as T4", phase, other_timer);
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
	test_block_prescalers();
	test_cascade();
	test_software_edges();
	test_t3_reload();
	test_alternate_reload();
	test_reload_limits();
	test_running_changes();
	test_prescaler_phase();
	return test_finish();
}
