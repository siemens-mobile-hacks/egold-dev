#include "irq.h"
#include "printf.h"
#include "test.h"

#define CLASS_A_FLAGS (CORE_TFR_NMI | CORE_TFR_STKOF | CORE_TFR_STKUF)
#define EVENTS_MAX 8

enum event {
	EVENT_NONE,
	EVENT_NMI,
	EVENT_NMI_END,
	EVENT_OVERFLOW,
	EVENT_OVERFLOW_END,
	EVENT_UNDERFLOW,
	EVENT_UNDERFLOW_END,
	EVENT_CLASS_B,
	EVENT_CLASS_B_END,
};

struct trap_case {
	const char *name;
	uint16_t flags;
	uint16_t nested_flags;
	enum event events[EVENTS_MAX];
};

static const struct trap_case TRAP_CASES[] = {
	{ "NMI", CORE_TFR_NMI, 0, { EVENT_NMI, EVENT_NMI_END } },
	{ "stack overflow", CORE_TFR_STKOF, 0, { EVENT_OVERFLOW, EVENT_OVERFLOW_END } },
	{ "stack underflow", CORE_TFR_STKUF, 0, { EVENT_UNDERFLOW, EVENT_UNDERFLOW_END } },
	{ "undefined opcode", CORE_TFR_UNDOPC, 0, { EVENT_CLASS_B, EVENT_CLASS_B_END } },
	{ "all class A traps at once", CLASS_A_FLAGS, 0,
		{ EVENT_NMI, EVENT_NMI_END, EVENT_OVERFLOW, EVENT_OVERFLOW_END, EVENT_UNDERFLOW, EVENT_UNDERFLOW_END } },
	{ "class A and class B at once", CORE_TFR_STKOF | CORE_TFR_UNDOPC, 0,
		{ EVENT_OVERFLOW, EVENT_OVERFLOW_END, EVENT_CLASS_B, EVENT_CLASS_B_END } },
	{ "class B waits for the end of class A", CORE_TFR_STKOF, CORE_TFR_UNDOPC,
		{ EVENT_OVERFLOW, EVENT_OVERFLOW_END, EVENT_CLASS_B, EVENT_CLASS_B_END } },
	{ "class A interrupts class B", CORE_TFR_UNDOPC, CORE_TFR_STKOF,
		{ EVENT_CLASS_B, EVENT_OVERFLOW, EVENT_OVERFLOW_END, EVENT_CLASS_B_END } },
	{ "NMI waits for the end of another class A trap", CORE_TFR_STKOF, CORE_TFR_NMI,
		{ EVENT_OVERFLOW, EVENT_OVERFLOW_END, EVENT_NMI, EVENT_NMI_END } },
};

static volatile uint16_t events[EVENTS_MAX];
static volatile uint16_t event_count;
static volatile uint16_t nested_flags;

static void add_event(enum event event) {
	if (event_count < EVENTS_MAX)
		events[event_count] = event;
	event_count++;
}

// Raises the flags of the case in the first handler only.
static void handle_trap(uint16_t flag, enum event event) {
	add_event(event);
	CORE_TFR &= ~flag;
	uint16_t raised = nested_flags;
	nested_flags = 0;
	CORE_TFR |= raised;
	test_settle();
	add_event(event + 1);
}

__attribute__((interrupt(TRAP_NMI))) static void handle_nmi(void) {
	handle_trap(CORE_TFR_NMI, EVENT_NMI);
}

__attribute__((interrupt(TRAP_STACK_OVERFLOW))) static void handle_overflow(void) {
	handle_trap(CORE_TFR_STKOF, EVENT_OVERFLOW);
}

__attribute__((interrupt(TRAP_STACK_UNDERFLOW))) static void handle_underflow(void) {
	handle_trap(CORE_TFR_STKUF, EVENT_UNDERFLOW);
}

__attribute__((interrupt(TRAP_CLASS_B))) static void handle_class_b(void) {
	handle_trap(CORE_TFR_UNDOPC, EVENT_CLASS_B);
}

static void run_case(const struct trap_case *trap) {
	for (uint16_t index = 0; index < EVENTS_MAX; index++)
		events[index] = EVENT_NONE;
	event_count = 0;
	nested_flags = trap->nested_flags;
	irq_set_handler(TRAP_NMI, handle_nmi);
	irq_set_handler(TRAP_STACK_OVERFLOW, handle_overflow);
	irq_set_handler(TRAP_STACK_UNDERFLOW, handle_underflow);
	irq_set_handler(TRAP_CLASS_B, handle_class_b);
	CORE_TFR |= trap->flags;
	test_settle();
	test_install_trap_handlers();

	bool is_expected = true;
	for (uint16_t index = 0; index < EVENTS_MAX; index++)
		is_expected &= events[index] == (uint16_t) trap->events[index];
	if (!test_check(trap->name, is_expected)) {
		printf("# %u events:", event_count);
		for (uint16_t index = 0; index < EVENTS_MAX; index++)
			printf(" %u", events[index]);
		printf("\n");
	}
}

int main(void) {
	test_start("Traps raised by software");
	for (unsigned int index = 0; index < ARRAY_SIZE(TRAP_CASES); index++)
		run_case(&TRAP_CASES[index]);
	return test_finish();
}
