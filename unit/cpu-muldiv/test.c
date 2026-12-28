#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

#define RESULT(address) (*(volatile uint16_t __huge *) (uint32_t) (address))
#define FLAGS (CORE_PSW_N | CORE_PSW_C | CORE_PSW_V | CORE_PSW_Z | CORE_PSW_E)
#define IRQ_ENABLED(level) (ITC_IC_IE | ((level) << ITC_IC_ILVL_SHIFT))
#define OPERAND_PAIRS 4

typedef uint32_t (*run_t)(uint32_t operand, uint16_t second, uint16_t gap);

struct operand_pair {
	uint32_t first;
	uint16_t second;
};

struct instruction_case {
	const char *name;
	run_t run;
	struct operand_pair operands[OPERAND_PAIRS];
};

struct return_case {
	const char *name;
	uint16_t (*run)(uint16_t destination, uint16_t source, uint16_t current_psw, uint16_t saved_psw);
	uint16_t expected;
};

uint32_t run_mul(uint32_t operand, uint16_t second, uint16_t gap);
uint32_t run_mulu(uint32_t operand, uint16_t second, uint16_t gap);
uint32_t run_div(uint32_t operand, uint16_t second, uint16_t gap);
uint32_t run_divu(uint32_t operand, uint16_t second, uint16_t gap);
uint32_t run_divl(uint32_t operand, uint16_t second, uint16_t gap);
uint32_t run_divlu(uint32_t operand, uint16_t second, uint16_t gap);
uint16_t return_to_add(uint16_t destination, uint16_t source, uint16_t current_psw, uint16_t saved_psw);
uint16_t return_to_mov(uint16_t destination, uint16_t source, uint16_t current_psw, uint16_t saved_psw);
uint16_t return_to_immediate(uint16_t destination, uint16_t source, uint16_t current_psw, uint16_t saved_psw);
void handle_request(void);
void handle_request_and_nest(void);
void nested_entry(void);
void handle_nested_request(void);

static const struct instruction_case INSTRUCTION_CASES[] = {
	{ "MUL", run_mul, { { 0x1234, 0xFEDC }, { 0x8000, 0x8000 }, { 0xFFFF, 0x0001 }, { 0x7FFF, 0x7FFF } } },
	{ "MULU", run_mulu, { { 0x1234, 0xFEDC }, { 0xFFFF, 0xFFFF }, { 0x0003, 0x0005 }, { 0x8000, 0x0002 } } },
	{ "DIV", run_div, { { 0x7FFF, 0x0007 }, { 0x8001, 0x0011 }, { 0x1234, 0xFFF0 }, { 0xFFFF, 0xFFFF } } },
	{ "DIVU", run_divu, { { 0xFFFF, 0x0007 }, { 0x8001, 0x0011 }, { 0x1234, 0x00F0 }, { 0x0005, 0xFFFF } } },
	{ "DIVL", run_divl, { { 1000001, 100 }, { -1000001UL, 100 }, { 1000001, (uint16_t) -100 }, { 0xFFFF, 100 } } },
	{ "DIVLU", run_divlu, { { 0x12345678, 0x4321 }, { 0xFFFE0000, 0xFFFF }, { 0x0001FFFF, 100 }, { 5, 7 } } },
};

static const struct return_case RETURN_CASES[] = {
	{ "ADD Rn, Rm", return_to_add, 0x3579 },
	{ "MOV Rn, Rm", return_to_mov, 0x2345 },
	{ "ADD Rn, #data16", return_to_immediate, 0x2345 },
};

static uint32_t run_interrupted(run_t run, const struct operand_pair *operands, uint16_t gap) {
	RESULT(RESULT_HANDLER_PSW) = 0;
	CORE_PSW |= CORE_PSW_IEN;
	uint32_t result = run(operands->first, operands->second, gap);
	CORE_PSW &= ~CORE_PSW_IEN;
	return result;
}

static void test_instruction(const struct instruction_case *instruction) {
	uint16_t wrong_results = 0;
	uint16_t wrong_flags = 0;
	uint16_t wrong_marks = 0;
	uint16_t interrupted = 0;
	for (uint16_t pair = 0; pair < OPERAND_PAIRS; pair++) {
		const struct operand_pair *operands = &instruction->operands[pair];
		uint32_t expected = instruction->run(operands->first, operands->second, 0);
		uint16_t expected_flags = RESULT(RESULT_PSW) & FLAGS;
		IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(5);
		printf("# %s %08lX, %04X: MD=%08lX, flags %02X, MULIP at", instruction->name, operands->first,
			operands->second, expected, expected_flags);
		for (uint16_t gap = 0; gap <= MAX_GAP; gap++) {
			uint32_t result = run_interrupted(instruction->run, operands, gap);
			wrong_results += result != expected;
			wrong_flags += (RESULT(RESULT_PSW) & FLAGS) != expected_flags;
			wrong_marks += (RESULT(RESULT_MDC) & CORE_MDC_MDRIU) == 0;
			if (RESULT(RESULT_HANDLER_PSW) & CORE_PSW_MULIP) {
				interrupted++;
				printf(" %u", gap);
			}
		}
		printf("\n");
	}
	test_category(instruction->name);
	// QEMU runs MUL and DIV as one step: a check for requests inside of them would slow down every such instruction.
	// Interrupts come after the instruction there, so MULIP is never set.
	if (test_is_qemu()) {
		test_skip("an interrupt comes inside the instruction", "QEMU runs MUL and DIV at once");
	} else {
		test_check("an interrupt comes inside the instruction", interrupted != 0);
	}
	test_eq_u32("wrong results", 0, wrong_results);
	test_eq_u32("wrong flags", 0, wrong_flags);
	test_eq_u32("results without MDRIU", 0, wrong_marks);
}

static void test_nested_requests(void) {
	const struct operand_pair *operands = &INSTRUCTION_CASES[0].operands[0];
	uint32_t expected = run_mul(operands->first, operands->second, 0);
	IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(5);
	IRQ_CONTROL(GPT_T3_IRQ) = IRQ_ENABLED(6);
	irq_set_handler(GPT_T4_IRQ, handle_request_and_nest);
	irq_set_handler(GPT_T3_IRQ, handle_nested_request);

	uint16_t wrong_results = 0;
	uint16_t wrong_nested_results = 0;
	uint16_t both_interrupted = 0;
	for (uint16_t gap = 0; gap <= MAX_GAP; gap++) {
		for (uint16_t nested_gap = 0; nested_gap <= MAX_GAP; nested_gap++) {
			RESULT(RESULT_NESTED_PSW) = 0;
			RESULT(NESTED_ENTRY) = (uint16_t) (uint32_t) nested_entry - 2 * nested_gap;
			wrong_results += run_interrupted(run_mul, operands, gap) != expected;
			uint32_t nested = RESULT(RESULT_NESTED_LOW) | ((uint32_t) RESULT(RESULT_NESTED_HIGH) << 16);
			wrong_nested_results += nested != (uint32_t) HANDLER_FACTOR * HANDLER_FACTOR;
			both_interrupted += (RESULT(RESULT_HANDLER_PSW) & RESULT(RESULT_NESTED_PSW) & CORE_PSW_MULIP) != 0;
		}
	}
	IRQ_CONTROL(GPT_T3_IRQ) = 0;
	test_category("Multiplication in an interrupted handler");
	// QEMU never interrupts a multiplication, see test_instruction().
	if (test_is_qemu()) {
		test_skip("both multiplications are interrupted together", "QEMU runs MUL and DIV at once");
	} else {
		test_check("both multiplications are interrupted together", both_interrupted != 0);
	}
	test_eq_u32("wrong results of the first multiplication", 0, wrong_results);
	test_eq_u32("wrong results of the handler", 0, wrong_nested_results);
}

static void test_return_to_other_instruction(void) {
	test_category("RETI with MULIP to an instruction that does not use MD");
	for (unsigned int index = 0; index < ARRAY_SIZE(RETURN_CASES); index++) {
		const struct return_case *target = &RETURN_CASES[index];
		test_eq_u32(target->name, target->expected, target->run(0x1234, 0x2345, 0, 0));
		test_eq_u32("MULIP in PSW", target->expected, target->run(0x1234, 0x2345, CORE_PSW_MULIP, 0));
		test_eq_u32("MULIP on the stack", target->expected, target->run(0x1234, 0x2345, 0, CORE_PSW_MULIP));
	}
}

int main(void) {
	test_start("Interrupted multiplication and division");
	irq_set_handler(GPT_T4_IRQ, handle_request);
	for (unsigned int index = 0; index < ARRAY_SIZE(INSTRUCTION_CASES); index++)
		test_instruction(&INSTRUCTION_CASES[index]);
	test_nested_requests();
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	test_return_to_other_instruction();
	return test_finish();
}
