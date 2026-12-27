#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

#define CLASS_A_FLAGS (CORE_TFR_NMI | CORE_TFR_STKOF | CORE_TFR_STKUF)
#define EVENTS_MAX 8
// An interrupt pushes PSW, CSP and IP.
#define PUSHED_BYTES 6
#define LOG_WORD(index) (*(volatile uint16_t __huge *) (uint32_t) (ENTRY_LOG + 2 * (index)))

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

void interrupt_at_limit(uint16_t depth);
void interrupt_at_limit_end(void);
void handle_interrupt_entry(void);
void handle_overflow_entry(void);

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

static void test_overflow_of_interrupt(void) {
	irq_set_handler(GPT_T4_IRQ, handle_interrupt_entry);
	irq_set_handler(TRAP_STACK_OVERFLOW, handle_overflow_entry);
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	for (uint16_t depth = 0; depth <= PUSHED_BYTES; depth += 2) {
		for (uint16_t index = 0; index < ENTRY_LOG_WORDS; index++)
			LOG_WORD(index) = 0;
		interrupt_at_limit(depth);
		uint16_t interrupt = depth == PUSHED_BYTES ? 0 : 2;
		test_category("Interrupt close to STKOV");
		printf("# SP is %u bytes above STKOV\n", depth);
		if (depth < PUSHED_BYTES) {
			test_eq_u32("the overflow trap runs first", ENTRY_OVERFLOW, LOG_WORD(0));
			test_eq_u32("the trap returns to the vector of the interrupt", GPT_T4_IRQ * 4, LOG_WORD(1));
		} else {
			test_eq_u32("no trap", 0, LOG_WORD(2));
		}
		test_eq_u32("the interrupt handler runs", ENTRY_INTERRUPT, LOG_WORD(interrupt));
		test_check("the interrupt returns to the interrupted code",
			LOG_WORD(interrupt + 1) > (uint16_t) (uint32_t) interrupt_at_limit
				&& LOG_WORD(interrupt + 1) < (uint16_t) (uint32_t) interrupt_at_limit_end);
	}
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	test_install_trap_handlers();
}

int main(void) {
	test_start("Traps raised by software");
	for (unsigned int index = 0; index < ARRAY_SIZE(TRAP_CASES); index++)
		run_case(&TRAP_CASES[index]);
	test_overflow_of_interrupt();
	return test_finish();
}
