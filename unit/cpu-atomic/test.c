#include "irq.h"
#include "pec.h"
#include "printf.h"
#include "test.h"

#define NO_INTERRUPT 0xFFFF
#define PEC_CHANNEL_0 (ITC_IC_IE | (14 << ITC_IC_ILVL_SHIFT))
// R4 of the register bank of start.S.
#define R4_ADDRESS 0xFB08
// 5 ms of T4 with the divider 8.
#define IDLE_T4_TICKS 16250
#define IDLE_US 5000

struct sequence_case {
	const char *name;
	void (*run)(void);
	uint16_t expected_count;
};

volatile uint16_t __huge interrupted_count;
static volatile uint16_t __huge transferred_count;

void count_at_interrupt(void);
void count_at_stack_overflow(void);
void sequence_unlocked(void);
void sequence_atomic_1(void);
void sequence_atomic_2(void);
void sequence_atomic_3(void);
void sequence_atomic_4(void);
void sequence_extr(void);
void sequence_extp(void);
void sequence_exts(void);
void sequence_extpr(void);
void sequence_extsr(void);
void sequence_reserved_01(void);
void sequence_reserved_11(void);
void sequence_nested(void);
void stack_sequence_unlocked(void);
void stack_sequence_atomic_4(void);
void stack_sequence_extr(void);
void stack_sequence_extp(void);
void stack_sequence_exts(void);
void idle_sequence_unlocked(void);
void idle_sequence_atomic_4(void);

static const struct sequence_case SEQUENCE_CASES[] = {
	{ "no lock", sequence_unlocked, 1 },
	{ "ATOMIC #1", sequence_atomic_1, 1 },
	{ "ATOMIC #2", sequence_atomic_2, 2 },
	{ "ATOMIC #3", sequence_atomic_3, 3 },
	{ "ATOMIC #4", sequence_atomic_4, 4 },
	{ "EXTR #4", sequence_extr, 4 },
	{ "EXTP #4", sequence_extp, 4 },
	{ "EXTS #4", sequence_exts, 4 },
	{ "EXTPR #4", sequence_extpr, 4 },
	{ "EXTSR #4", sequence_extsr, 4 },
	{ "D1 with the code 01", sequence_reserved_01, 1 },
	{ "D1 with the code 11", sequence_reserved_11, 1 },
	{ "ATOMIC #4 at the end of ATOMIC #4", sequence_nested, 7 },
};

static void run_sequences(void) {
	for (unsigned int index = 0; index < ARRAY_SIZE(SEQUENCE_CASES); index++) {
		const struct sequence_case *sequence = &SEQUENCE_CASES[index];
		interrupted_count = NO_INTERRUPT;
		CORE_PSW |= CORE_PSW_IEN;
		test_settle();
		sequence->run();
		CORE_PSW &= ~CORE_PSW_IEN;
		test_eq_u32(sequence->name, sequence->expected_count, interrupted_count);
	}
}

static void test_interrupts(void) {
	test_category("Instructions before an interrupt");
	irq_set_handler(GPT_T4_IRQ, count_at_interrupt);
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	run_sequences();
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
}

static void test_pec(void) {
	test_category("Instructions before a PEC transfer");
	uint32_t destination = (uint32_t) &interrupted_count;
	PEC_POINTERS[0].source = R4_ADDRESS;
	PEC_POINTERS[0].destination = destination;
	PEC_PECSN0_0 = (destination >> 16) << PEC_PECSN0__DST_SHIFT;
	PEC_PECC0_0 = PEC_PECC0__COUNT;
	IRQ_CONTROL(GPT_T4_IRQ) = PEC_CHANNEL_0;
	run_sequences();
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	PEC_PECC0_0 = 0;
}

static uint16_t count_before_stack_trap(void (*run)(void)) {
	interrupted_count = NO_INTERRUPT;
	irq_set_handler(TRAP_STACK_OVERFLOW, count_at_stack_overflow);
	run();
	test_install_trap_handlers();
	return interrupted_count;
}

static void test_stack_trap(void) {
	test_category("Instructions before a class A trap");
	test_eq_u32("without a lock the trap comes right after the PUSH", 0,
		count_before_stack_trap(stack_sequence_unlocked));
	test_eq_u32("ATOMIC #4 delays the trap to its end", 3, count_before_stack_trap(stack_sequence_atomic_4));
	test_eq_u32("EXTR #4 delays the trap to its end", 3, count_before_stack_trap(stack_sequence_extr));
	test_eq_u32("EXTP #4 delays the trap to its end", 3, count_before_stack_trap(stack_sequence_extp));
	test_eq_u32("EXTS #4 delays the trap to its end", 3, count_before_stack_trap(stack_sequence_exts));
}

static void test_idle_sequence(const char *name, void (*run)(void), uint16_t expected_count) {
	interrupted_count = NO_INTERRUPT;
	GPT_T4 = -IDLE_T4_TICKS;
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	stopwatch_t start = stopwatch_get();
	GPT_T4CON = GPT_T4CON_T4R;
	run();
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	CORE_PSW &= ~CORE_PSW_IEN;
	GPT_T4CON = 0;
	test_eq_u32(name, expected_count, interrupted_count);
	test_check("the core sleeps until the request", elapsed_us >= IDLE_US * 98UL / 100);
}

static void test_idle(void) {
	test_category("Instructions between IDLE and the interrupt");
	irq_set_handler(GPT_T4_IRQ, count_at_interrupt);
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	test_idle_sequence("no lock", idle_sequence_unlocked, 0);
	test_idle_sequence("IDLE in ATOMIC #4", idle_sequence_atomic_4, 3);
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
}

// T4 requests a PEC transfer, T2 an interrupt after twice the time.
static void test_idle_transfer(
	const char *name,
	void (*run)(void),
	uint16_t transfer_count,
	uint16_t interrupt_count,
	uint32_t sleep_us
) {
	test_category(name);
	uint32_t destination = (uint32_t) &transferred_count;
	PEC_POINTERS[0].source = R4_ADDRESS;
	PEC_POINTERS[0].destination = destination;
	PEC_PECSN0_0 = (destination >> 16) << PEC_PECSN0__DST_SHIFT;
	PEC_PECC0_0 = PEC_PECC0__COUNT;
	irq_set_handler(GPT_T2_IRQ, count_at_interrupt);
	IRQ_CONTROL(GPT_T4_IRQ) = PEC_CHANNEL_0;
	IRQ_CONTROL(GPT_T2_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	interrupted_count = NO_INTERRUPT;
	transferred_count = NO_INTERRUPT;
	GPT_T4 = -IDLE_T4_TICKS;
	GPT_T2 = -2 * IDLE_T4_TICKS;
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	stopwatch_t start = stopwatch_get();
	GPT_T4CON = GPT_T4CON_T4R;
	GPT_T2CON = GPT_T2CON_T2R;
	run();
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	CORE_PSW &= ~CORE_PSW_IEN;
	GPT_T4CON = 0;
	GPT_T2CON = 0;
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	IRQ_CONTROL(GPT_T2_IRQ) = 0;
	PEC_PECC0_0 = 0;
	printf("# the core slept for %lu us\n", elapsed_us);
	test_eq_u32("instructions before the transfer", transfer_count, transferred_count);
	test_eq_u32("instructions before the interrupt", interrupt_count, interrupted_count);
	test_check("the time in IDLE", test_in_range(elapsed_us, sleep_us * 98UL / 100, sleep_us * 102UL / 100));
}

int main(void) {
	test_start("Locked sequences");
	GPT_T4CON = 0;
	test_interrupts();
	test_pec();
	test_stack_trap();
	test_idle();
	test_idle_transfer("PEC transfer in IDLE", idle_sequence_unlocked, 0, 0, 2 * IDLE_US);
	test_idle_transfer("PEC transfer ends IDLE in ATOMIC #4", idle_sequence_atomic_4, 3, NO_INTERRUPT, IDLE_US);
	return test_finish();
}
