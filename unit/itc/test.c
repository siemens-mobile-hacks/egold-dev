#include "irq.h"
#include "nested.h"
#include "printf.h"
#include "test.h"

#define MAX_EVENTS 8
#define PENDING_REQUESTS 3
#define T6_FASTEST (GPT_T6CON_BPS2_DIV2 | GPT_T6CON_T6R)
#define T6_CLOCKS 2
#define IDLE_US 5000
#define IDLE_PRESCALER 3
#define IDLE_TICKS (IDLE_US * (CPU_OSC_FREQ / 1000000) / (8 << IDLE_PRESCALER))

// The requests are raised by software, the timers of these interrupts are stopped.
#define FIRST_IRQ GPT_T4_IRQ
#define SECOND_IRQ GPT_T5_IRQ

static volatile uint16_t events[MAX_EVENTS];
static volatile uint16_t event_count;
static volatile uint16_t handler_psw;
static volatile bool is_second_raised_in_handler;
static volatile bool is_repeated_in_handler;
volatile uint16_t nesting_depth;
volatile uint16_t deepest_nesting;

volatile uint16_t entry_count;
volatile uint16_t entry_values[PENDING_REQUESTS];
volatile uint16_t entry_stamp;

void handle_nested(void);
void count_between_requests(void);
void store_count(void);
uint16_t raise_and_stamp(void);
void store_stamp(void);
void raise_and_disable(void);

static volatile uint16_t __sfr *const NESTED_NODES[NESTED_LEVELS] = {
	&ITC_IC16, &ITC_IC17, &ITC_IC18, &ITC_IC19, &ITC_IC20, &ITC_IC21, &ITC_IC22, &ITC_IC23, &ITC_IC24, &ITC_IC25,
	&ITC_IC26, &ITC_IC27, &ITC_IC28,
};

static void record(uint16_t event) {
	if (event_count < MAX_EVENTS)
		events[event_count] = event;
	event_count++;
}

static void raise(volatile uint16_t __sfr *control) {
	*control |= ITC_IC_IR;
}

static uint16_t control_value(uint16_t level, uint16_t group) {
	return ITC_IC_IE | (level << ITC_IC_ILVL_SHIFT) | (group << ITC_IC_GLVL_SHIFT);
}

__attribute__((interrupt(FIRST_IRQ))) static void handle_first(void) {
	record(1);
	handler_psw = CORE_PSW;
	if (is_second_raised_in_handler) {
		raise(&IRQ_CONTROL(SECOND_IRQ));
		test_settle();
	}
	if (is_repeated_in_handler) {
		is_repeated_in_handler = false;
		raise(&IRQ_CONTROL(FIRST_IRQ));
		test_settle();
	}
	record(2);
}

__attribute__((interrupt(SECOND_IRQ))) static void handle_second(void) {
	record(3);
}

static void set_core_level(uint16_t level) {
	CORE_PSW = (CORE_PSW & ~CORE_PSW_ILVL) | (level << CORE_PSW_ILVL_SHIFT);
	test_settle();
}

static void enable_interrupts(void) {
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
}

static void reset_state(void) {
	CORE_PSW &= ~(CORE_PSW_IEN | CORE_PSW_ILVL);
	test_settle();
	IRQ_CONTROL(FIRST_IRQ) = 0;
	IRQ_CONTROL(SECOND_IRQ) = 0;
	is_second_raised_in_handler = false;
	is_repeated_in_handler = false;
	event_count = 0;
	for (uint16_t index = 0; index < MAX_EVENTS; index++)
		events[index] = 0;
}

static uint16_t event_order(void) {
	return (events[0] << 12) | (events[1] << 8) | (events[2] << 4) | events[3];
}

static void test_request(void) {
	test_category("One request");
	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 0);
	raise(&IRQ_CONTROL(FIRST_IRQ));
	test_settle();
	test_eq_u32("IEN=0 blocks the request", 0, event_count);
	test_check("the blocked request stays pending", (IRQ_CONTROL(FIRST_IRQ) & ITC_IC_IR) != 0);

	enable_interrupts();
	test_eq_u32("IEN=1 releases the request", 0x1200, event_order());
	test_eq_u32("the handler runs once", 2, event_count);
	test_check("the entry clears the request", (IRQ_CONTROL(FIRST_IRQ) & ITC_IC_IR) == 0);
	test_eq_u32("the handler runs on the level of the request", 5, handler_psw >> CORE_PSW_ILVL_SHIFT);
	test_check("the entry keeps IEN", (handler_psw & CORE_PSW_IEN) != 0);
	test_eq_u32("the return restores the core level", 0, CORE_PSW >> CORE_PSW_ILVL_SHIFT);
}

static void test_blocked_requests(void) {
	test_category("Masks");
	reset_state();
	enable_interrupts();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 0) & ~ITC_IC_IE;
	raise(&IRQ_CONTROL(FIRST_IRQ));
	test_settle();
	test_eq_u32("IE=0 blocks the request", 0, event_count);
	IRQ_CONTROL(FIRST_IRQ) |= ITC_IC_IE;
	test_settle();
	test_eq_u32("IE=1 releases the request", 0x1200, event_order());

	reset_state();
	enable_interrupts();
	IRQ_CONTROL(FIRST_IRQ) = control_value(0, 3);
	raise(&IRQ_CONTROL(FIRST_IRQ));
	test_settle();
	test_eq_u32("the level 0 never interrupts", 0, event_count);

	reset_state();
	set_core_level(5);
	enable_interrupts();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 3);
	raise(&IRQ_CONTROL(FIRST_IRQ));
	test_settle();
	test_eq_u32("the core level blocks an equal level", 0, event_count);
	set_core_level(4);
	test_eq_u32("a lower core level releases the request", 0x1200, event_order());
}

static void test_pending_changes(void) {
	test_category("Changes of a pending request");
	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 0);
	raise(&IRQ_CONTROL(FIRST_IRQ));
	test_settle();
	IRQ_CONTROL(FIRST_IRQ) &= ~ITC_IC_IR;
	enable_interrupts();
	test_eq_u32("a cleared request does not interrupt", 0, event_count);

	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 0);
	raise(&IRQ_CONTROL(FIRST_IRQ));
	test_settle();
	IRQ_CONTROL(FIRST_IRQ) &= ~ITC_IC_IE;
	enable_interrupts();
	test_eq_u32("a request masked while pending does not interrupt", 0, event_count);

	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = control_value(6, 0);
	IRQ_CONTROL(SECOND_IRQ) = control_value(5, 0);
	raise(&IRQ_CONTROL(FIRST_IRQ));
	raise(&IRQ_CONTROL(SECOND_IRQ));
	test_settle();
	IRQ_CONTROL(FIRST_IRQ) = control_value(4, 0) | ITC_IC_IR;
	enable_interrupts();
	test_eq_u32("a new level of a pending request changes the order", 0x3120, event_order());

	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 0);
	is_repeated_in_handler = true;
	enable_interrupts();
	raise(&IRQ_CONTROL(FIRST_IRQ));
	test_settle();
	test_eq_u32("a request raised in its own handler runs it again", 0x1212, event_order());
}

static void test_arbitration(uint16_t first, uint16_t second, uint16_t expected, const char *name) {
	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = first;
	IRQ_CONTROL(SECOND_IRQ) = second;
	raise(&IRQ_CONTROL(FIRST_IRQ));
	raise(&IRQ_CONTROL(SECOND_IRQ));
	enable_interrupts();
	test_eq_u32(name, expected, event_order());
}

static void test_nesting(uint16_t second_level, uint16_t second_group, uint16_t expected, const char *name) {
	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 0);
	IRQ_CONTROL(SECOND_IRQ) = control_value(second_level, second_group);
	is_second_raised_in_handler = true;
	enable_interrupts();
	raise(&IRQ_CONTROL(FIRST_IRQ));
	test_settle();
	test_eq_u32(name, expected, event_order());
}

static void test_deep_nesting(void) {
	reset_state();
	nesting_depth = 0;
	deepest_nesting = 0;
	for (uint16_t index = 0; index < NESTED_LEVELS; index++) {
		irq_set_handler(FIRST_NESTED_IRQ + index, handle_nested);
		*NESTED_NODES[index] = control_value(index + 1, 0);
	}
	enable_interrupts();
	raise(NESTED_NODES[0]);
	test_settle();
	reset_state();
	for (uint16_t index = 0; index < NESTED_LEVELS; index++)
		*NESTED_NODES[index] = 0;
	test_eq_u32("the levels 1-13 nest", NESTED_LEVELS, deepest_nesting);
}

// T4 raises its request after IDLE_US. Returns the time that the core slept.
static uint32_t sleep_until_t4(uint16_t control) {
	IRQ_CONTROL(FIRST_IRQ) = control;
	GPT_T4 = -IDLE_TICKS;
	stopwatch_t start = stopwatch_get();
	GPT_T4CON = GPT_T4CON_T4R | IDLE_PRESCALER;
	__asm__ volatile("idle" ::: "memory");
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	GPT_T4CON = 0;
	return elapsed_us;
}

static bool is_idle_time(uint32_t elapsed_us) {
	return test_in_range(elapsed_us, IDLE_US * 98UL / 100, IDLE_US * 102UL / 100);
}

static void test_idle(void) {
	test_category("Idle mode");
	reset_state();
	enable_interrupts();
	uint32_t elapsed_us = sleep_until_t4(control_value(5, 0));
	uint16_t count = event_count;
	printf("# the core slept for %lu us of %u us\n", elapsed_us, IDLE_US);
	test_check("IDLE stops the core until the interrupt", is_idle_time(elapsed_us));
	test_eq_u32("the handler runs before the next instruction", 2, count);

	reset_state();
	elapsed_us = sleep_until_t4(control_value(5, 0));
	printf("# IEN=0: %lu us\n", elapsed_us);
	test_check("a request ends IDLE with IEN=0", is_idle_time(elapsed_us));
	test_eq_u32("the handler does not run with IEN=0", 0, event_count);

	reset_state();
	set_core_level(6);
	enable_interrupts();
	elapsed_us = sleep_until_t4(control_value(5, 0));
	count = event_count;
	reset_state();
	printf("# level 5 below the core level 6: %lu us\n", elapsed_us);
	test_check("a request below the core level ends IDLE", is_idle_time(elapsed_us));
	test_eq_u32("the handler below the core level does not run", 0, count);
}

static void test_equal_priority(void) {
	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 1);
	IRQ_CONTROL(SECOND_IRQ) = control_value(5, 1);
	raise(&IRQ_CONTROL(SECOND_IRQ));
	raise(&IRQ_CONTROL(FIRST_IRQ));
	enable_interrupts();
	test_eq_u32("the lower node goes first at the same level and group", 0x1230, event_order());
}

// The PEC counts of the channels are 0, so the levels 14 and 15 are ordinary interrupts.
static void test_highest_levels(void) {
	for (uint16_t level = 14; level <= 15; level++) {
		reset_state();
		handler_psw = 0;
		IRQ_CONTROL(FIRST_IRQ) = control_value(level, 0);
		enable_interrupts();
		raise(&IRQ_CONTROL(FIRST_IRQ));
		test_settle();
		reset_state();
		test_eq_u32("the levels 14 and 15 call the handler", level, handler_psw >> CORE_PSW_ILVL_SHIFT);
	}
}

static void test_entry_delays(void) {
	test_category("Delays");
	reset_state();
	entry_count = 0;
	for (uint16_t index = 0; index < PENDING_REQUESTS; index++) {
		irq_set_handler(FIRST_NESTED_IRQ + index, store_count);
		*NESTED_NODES[index] = control_value(5, index) | ITC_IC_IR;
	}
	count_between_requests();
	for (uint16_t index = 0; index < PENDING_REQUESTS; index++)
		*NESTED_NODES[index] = 0;
	test_eq_u32("every pending request calls the handler", PENDING_REQUESTS, entry_count);
	test_eq_u32("instructions between the set of IEN and the handler", 4, entry_values[0]);
	test_eq_u32("instructions between RETI and the next handler", 2, entry_values[1] - entry_values[0]);
	test_eq_u32("instructions after the second RETI", 2, entry_values[2] - entry_values[1]);

	irq_set_handler(FIRST_IRQ, store_stamp);
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 0);
	enable_interrupts();
	GPT_T6CON = T6_FASTEST;
	uint16_t start = raise_and_stamp();
	uint16_t clocks = (entry_stamp - start) * T6_CLOCKS;
	stopwatch_init();
	printf("# %u clocks from the request to the first read in the handler\n", clocks);
	// The entry reads the vector from the external RAM. QEMU does not count these bus cycles, so the entry takes
	// 22 clocks there.
	if (test_is_qemu()) {
		test_skip("the entry takes 26-40 clocks", "QEMU does not count bus cycles");
	} else {
		test_check("the entry takes 26-40 clocks", test_in_range(clocks, 26, 40));
	}

	irq_set_handler(FIRST_IRQ, handle_first);
	event_count = 0;
	raise_and_disable();
	test_eq_u32("BCLR IEN right after the request cancels the entry", 0, event_count);
	reset_state();
}

int main(void) {
	test_start("Interrupt controller");
	GPT_T4CON = 0;
	GPT_T5CON = 0;
	irq_set_handler(FIRST_IRQ, handle_first);
	irq_set_handler(SECOND_IRQ, handle_second);

	test_request();
	test_blocked_requests();
	test_pending_changes();

	test_category("Arbitration");
	test_arbitration(control_value(5, 0), control_value(6, 0), 0x3120, "the higher level goes first");
	test_arbitration(control_value(5, 0), control_value(5, 1), 0x3120, "the higher group goes first");
	test_arbitration(control_value(6, 0), control_value(5, 3), 0x1230, "the level outranks the group");
	test_arbitration(control_value(5, 3), control_value(5, 0) | ITC_IC_GPX, 0x3120, "GPX outranks the group");
	test_arbitration(control_value(6, 0), control_value(5, 0) | ITC_IC_GPX, 0x1230, "the level outranks GPX");

	test_equal_priority();
	test_highest_levels();

	test_category("Nesting");
	test_nesting(6, 0, 0x1320, "a higher level interrupts the handler");
	test_nesting(5, 3, 0x1230, "a higher group of the same level waits");
	test_nesting(4, 0, 0x1230, "a lower level waits");
	test_deep_nesting();

	test_entry_delays();
	test_idle();
	return test_finish();
}
