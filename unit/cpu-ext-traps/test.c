#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

#define WORD(address) (*(volatile uint16_t __huge *) (address))
#define RESULT(address) WORD((uint32_t) (address))
#define SHARED_VALUE 0x1111
#define PAGE_VALUE 0x2222
#define SEGMENT_VALUE 0x3333
#define SPECIAL_VALUE 0x0E82
#define TWICE(value) (((uint32_t) (value) << 16) | (value))

#define DECLARE_FAULT_CASES(sequence, fault) \
	uint32_t sequence ## _ ## fault ## _1(void); \
	uint32_t sequence ## _ ## fault ## _2(void)
#define DECLARE_FAULTS(fault) \
	DECLARE_FAULT_CASES(extp, fault); \
	DECLARE_FAULT_CASES(exts, fault); \
	DECLARE_FAULT_CASES(extr, fault); \
	uint16_t locked_ ## fault(void)
DECLARE_FAULTS(no_trap);
DECLARE_FAULTS(undefined_opcode);
DECLARE_FAULTS(protection_fault);
DECLARE_FAULTS(illegal_operand);

uint32_t trap_extp(void);
uint32_t trap_exts(void);
uint32_t trap_extr(void);
void raise_undefined_opcode(void);
void finish_handler(void);
void raise_two_traps(void);
void handle_request(void);
uint32_t scxt_with_two_traps(void);
void handle_scxt_overflow(void);
void handle_class_b(void);
void handle_class_b_without_reads(void);
void handle_stack_overflow(void);
void handle_without_return(void);
void handle_trap_with_memory(void);
void handle_trap_with_special(void);

struct fault_case {
	const char *name;
	uint16_t flag;
	uint32_t (*extp[2])(void);
	uint32_t (*exts[2])(void);
	uint32_t (*extr[2])(void);
	uint16_t (*locked)(void);
};

#define FAULT_CASE(name, flag, fault) { \
	name, flag, \
	{ extp_ ## fault ## _1, extp_ ## fault ## _2 }, \
	{ exts_ ## fault ## _1, exts_ ## fault ## _2 }, \
	{ extr_ ## fault ## _1, extr_ ## fault ## _2 }, \
	locked_ ## fault, \
}

static const struct fault_case FAULT_CASES[] = {
	FAULT_CASE("undefined opcode", CORE_TFR_UNDOPC, undefined_opcode),
	FAULT_CASE("protection fault", CORE_TFR_PRTFLT, protection_fault),
	FAULT_CASE("illegal operand", CORE_TFR_ILLOPA, illegal_operand),
};

// The register with the same number in the SFR area.
static uint16_t standard_special;

static void clear_results(void) {
	for (uint16_t index = 0; index < RESULT_WORDS; index++)
		RESULT(RESULTS + 2 * index) = 0;
}

static void check_reads(const char *name, uint16_t expected, uint32_t (*kernel)(void)) {
	uint32_t reads = kernel();
	test_eq_u32(name, TWICE(expected), reads);
}

static void check_handler_reads(void) {
	test_eq_u32("EXTP works in the handler", PAGE_VALUE, RESULT(RESULT_PAGE));
	test_eq_u32("EXTS works in the handler", SEGMENT_VALUE, RESULT(RESULT_SEGMENT));
	test_eq_u32("EXTR works in the handler", SPECIAL_VALUE, RESULT(RESULT_SPECIAL));
}

static void test_without_trap(void) {
	test_category("Sequences without a trap");
	for (uint16_t index = 0; index < 2; index++) {
		check_reads("EXTP selects the page", PAGE_VALUE, index == 0 ? extp_no_trap_1 : extp_no_trap_2);
		check_reads("EXTS selects the segment", SEGMENT_VALUE, index == 0 ? exts_no_trap_1 : exts_no_trap_2);
		check_reads("EXTR selects the ESFR area", SPECIAL_VALUE, index == 0 ? extr_no_trap_1 : extr_no_trap_2);
	}
}

static void test_fault(const struct fault_case *fault) {
	test_category(fault->name);
	for (uint16_t index = 0; index < 2; index++) {
		clear_results();
		check_reads("the trap ends EXTP", SHARED_VALUE, fault->extp[index]);
		check_reads("the trap ends EXTS", SHARED_VALUE, fault->exts[index]);
		check_reads("the trap ends EXTR", standard_special, fault->extr[index]);
		test_eq_u32("the handler runs in every sequence", 3, RESULT(RESULT_RUNS));
	}
	test_eq_u32("the flag of the trap", fault->flag, RESULT(RESULT_FLAGS));
	check_handler_reads();
}

static void test_locked_requests(void) {
	test_category("Interrupt after a trap in ATOMIC #4");
	irq_set_handler(GPT_T4_IRQ, handle_request);
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	uint16_t without_trap = locked_no_trap();
	uint16_t counts[ARRAY_SIZE(FAULT_CASES)];
	for (unsigned int index = 0; index < ARRAY_SIZE(FAULT_CASES); index++)
		counts[index] = FAULT_CASES[index].locked();
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(GPT_T4_IRQ) = 0;

	test_eq_u32("without a trap three more instructions run", 3, without_trap);
	for (unsigned int index = 0; index < ARRAY_SIZE(FAULT_CASES); index++) {
		// After RETI the phone runs one or two instructions before the next interrupt, probably depending on the phase
		// of the arbitration. Tracking this phase would need the clock of every instruction and slow down all code,
		// so QEMU always runs two.
		if (test_is_qemu()) {
			test_skip(FAULT_CASES[index].name, "QEMU has no phase of the interrupt arbitration");
		} else {
			test_eq_u32(FAULT_CASES[index].name, 1, counts[index]);
		}
	}
}

static void test_two_traps(void) {
	test_category("Class A handler with a waiting class B trap");
	clear_results();
	irq_set_handler(TRAP_STACK_OVERFLOW, handle_stack_overflow);
	irq_set_handler(TRAP_CLASS_B, handle_class_b_without_reads);
	raise_two_traps();
	test_eq_u32("both flags are set in the class A handler", CORE_TFR_STKOF | CORE_TFR_UNDOPC, RESULT(RESULT_FLAGS));
	check_handler_reads();
	test_eq_u32("the class B handler runs once after it", 1, RESULT(RESULT_RUNS));
}

static void test_scxt(void) {
	test_category("SCXT with an odd address and a stack overflow");
	clear_results();
	irq_set_handler(TRAP_STACK_OVERFLOW, handle_scxt_overflow);
	irq_set_handler(TRAP_CLASS_B, handle_class_b_without_reads);
	uint32_t words = scxt_with_two_traps();
	test_eq_u32("both flags are set in the class A handler", CORE_TFR_STKOF | CORE_TFR_ILLOPA, RESULT(RESULT_FLAGS));
	test_eq_u32("the class B handler runs once", 1, RESULT(RESULT_RUNS));
	test_eq_u32("the register takes the word", SHARED_VALUE, (uint16_t) words);
	test_eq_u32("the old value is on the stack", SAVED_VALUE, (uint16_t) (words >> 16));
}

static void test_software_trap(void) {
	test_category("TRAP does not end a sequence");
	irq_set_handler(TEST_TRAP, handle_trap_with_memory);
	check_reads("EXTP works in the first instructions of the handler", PAGE_VALUE, trap_extp);
	check_reads("EXTS works in the first instructions of the handler", SEGMENT_VALUE, trap_exts);
	irq_set_handler(TEST_TRAP, handle_trap_with_special);
	check_reads("EXTR works in the first instructions of the handler", SPECIAL_VALUE, trap_extr);
}

static void test_unfinished_handler(void) {
	test_category("Handler that goes on without RETI");
	clear_results();
	irq_set_handler(TRAP_CLASS_B, handle_without_return);
	raise_undefined_opcode();
	test_eq_u32("the first trap calls the handler", 1, RESULT(RESULT_RUNS));

	irq_set_handler(TRAP_CLASS_B, handle_class_b);
	raise_undefined_opcode();
	uint16_t flags = CORE_TFR;
	uint16_t runs = RESULT(RESULT_RUNS);
	finish_handler();
	test_eq_u32("the next trap sets its flag", CORE_TFR_UNDOPC, flags);
	test_eq_u32("the next trap waits", 1, runs);
	test_eq_u32("RETI releases the waiting trap", 2, RESULT(RESULT_RUNS));
}

int main(void) {
	test_start("Traps in extended sequences");
	WORD(SHARED_WORD) = SHARED_VALUE;
	WORD(OTHER_PAGE_WORD) = PAGE_VALUE;
	WORD(OTHER_SEGMENT_WORD) = SEGMENT_VALUE;
	uint16_t saved_special = XBUS_XADRS1_3;
	XBUS_XADRS1_3 = SPECIAL_VALUE;
	standard_special = EBU_ADDRSEL1_1;
	irq_set_handler(TRAP_CLASS_B, handle_class_b);

	test_without_trap();
	for (unsigned int index = 0; index < ARRAY_SIZE(FAULT_CASES); index++)
		test_fault(&FAULT_CASES[index]);
	test_locked_requests();
	test_two_traps();
	test_scxt();
	test_software_trap();
	test_unfinished_handler();

	XBUS_XADRS1_3 = saved_special;
	test_install_trap_handlers();
	return test_finish();
}
