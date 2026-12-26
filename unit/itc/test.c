#include "irq.h"
#include "printf.h"
#include "test.h"

#define MAX_EVENTS 8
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

static void test_idle(void) {
	test_category("Idle mode");
	reset_state();
	IRQ_CONTROL(FIRST_IRQ) = control_value(5, 0);
	GPT_T4 = -IDLE_TICKS;
	enable_interrupts();
	stopwatch_t start = stopwatch_get();
	GPT_T4CON = GPT_T4CON_T4R | IDLE_PRESCALER;
	__asm__ volatile("idle" ::: "memory");
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	uint16_t count = event_count;
	GPT_T4CON = 0;
	reset_state();
	printf("# the core slept for %lu us of %u us\n", elapsed_us, IDLE_US);
	test_check("IDLE stops the core until the interrupt", test_in_range(elapsed_us, IDLE_US * 98UL / 100,
		IDLE_US * 102UL / 100));
	test_eq_u32("the handler runs before the next instruction", 2, count);
}

int main(void) {
	test_start("Interrupt controller");
	GPT_T4CON = 0;
	GPT_T5CON = 0;
	irq_set_handler(FIRST_IRQ, handle_first);
	irq_set_handler(SECOND_IRQ, handle_second);

	test_request();
	test_blocked_requests();

	test_category("Arbitration");
	test_arbitration(control_value(5, 0), control_value(6, 0), 0x3120, "the higher level goes first");
	test_arbitration(control_value(5, 0), control_value(5, 1), 0x3120, "the higher group goes first");
	test_arbitration(control_value(6, 0), control_value(5, 3), 0x1230, "the level outranks the group");

	test_category("Nesting");
	test_nesting(6, 0, 0x1320, "a higher level interrupts the handler");
	test_nesting(5, 3, 0x1230, "a higher group of the same level waits");
	test_nesting(4, 0, 0x1230, "a lower level waits");

	test_idle();
	return test_finish();
}
