#include "irq.h"
#include "kernels.h"
#include "test.h"

#define SEGMENT_SIZE 0x10000UL
#define WORD(address) (*(volatile uint16_t __huge *) (uint32_t) (address))

typedef uint16_t (*fetch_t)(uint16_t syscon);
typedef void (*sequence_t)(uint16_t syscon);

uint16_t fetch_segment_0(uint16_t syscon);
uint16_t fetch_segment_1(uint16_t syscon);
void run_sequence(uint16_t syscon);
void handle_trap(void);
void kernels_end(void);

static void copy_code(uint32_t address, uint32_t start, uint32_t end) {
	for (uint32_t offset = 0; offset < end - start; offset += 2)
		WORD(address + offset) = WORD(start + offset);
}

static uint16_t fetch(uint32_t address, uint16_t syscon) {
	copy_code(address, (uint32_t) fetch_segment_0, (uint32_t) fetch_segment_1);
	copy_code(address + SEGMENT_SIZE, (uint32_t) fetch_segment_1, (uint32_t) run_sequence);
	return ((fetch_t) address)(syscon);
}

// Without segmentation the code of 0000-7FFF comes from the internal ROM and SRAM at 010000-017FFF.
static void test_fetch(void) {
	test_category("Source of the code");
	uint16_t segmented = CORE_SYSCON;
	uint16_t unsegmented = segmented | CORE_SYSCON_SGTDIS;
	test_eq_u32("2000 with segmentation is external", MARK_SEGMENT_0, fetch(FETCH_LOW_OFFSET, segmented));
	test_eq_u32("A800 without segmentation is external", MARK_SEGMENT_0, fetch(FETCH_HIGH_OFFSET, unsegmented));
	test_eq_u32("2000 without segmentation is internal", MARK_SEGMENT_1, fetch(FETCH_LOW_OFFSET, unsegmented));
	test_eq_u32("2000 without segmentation is internal with ROMEN=0", MARK_SEGMENT_1,
		fetch(FETCH_LOW_OFFSET, unsegmented & ~CORE_SYSCON_ROMEN));
	test_eq_u32("2000 without segmentation is internal with ROMS1=0", MARK_SEGMENT_1,
		fetch(FETCH_LOW_OFFSET, unsegmented & ~CORE_SYSCON_ROMS1));
}

// The vectors in the external RAM work only with ROMEN=0.
static void test_sequence(const char *name, uint16_t segment) {
	test_category(name);
	uint32_t address = segment * SEGMENT_SIZE + SEQUENCE_OFFSET;
	uint32_t handler = SEQUENCE_OFFSET + (uint32_t) handle_trap - (uint32_t) run_sequence;
	copy_code(SEQUENCE_OFFSET, (uint32_t) run_sequence, (uint32_t) kernels_end);
	copy_code(address, (uint32_t) run_sequence, (uint32_t) kernels_end);
	irq_set_handler(TEST_TRAP, (irq_handler_t) handler);
	irq_set_handler(GPT_CAPREL_IRQ, (irq_handler_t) handler);
	IRQ_CONTROL(GPT_CAPREL_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	((sequence_t) address)((CORE_SYSCON | CORE_SYSCON_SGTDIS) & ~CORE_SYSCON_ROMEN);
	IRQ_CONTROL(GPT_CAPREL_IRQ) = 0;

	uint16_t start_sp = WORD(RESULT_START_SP);
	test_eq_u32("CSP does not change", segment, WORD(RESULT_CSP));
	test_eq_u32("CALLR pushes one word", start_sp - 2, WORD(RESULT_CALLR_SP));
	test_eq_u32("CALLS ignores its segment and pushes two words", start_sp - 4, WORD(RESULT_CALLS_SP));
	test_eq_u32("CALLS pushes the IP last", WORD(RESULT_CALLS_EXPECTED_IP), WORD(RESULT_CALLS_IP));
	test_eq_u32("CALLS pushes CSP", segment, WORD(RESULT_CALLS_CSP));
	test_eq_u32("TRAP pushes two words", start_sp - 4, WORD(RESULT_TRAP_SP));
	test_eq_u32("TRAP pushes the IP last", WORD(RESULT_TRAP_EXPECTED_IP), WORD(RESULT_TRAP_IP));
	test_eq_u32("TRAP pushes the PSW first", CORE_PSW_USR0, WORD(RESULT_TRAP_PSW) & CORE_PSW_USR0);
	test_eq_u32("the trap and the interrupt call the handler", 2, WORD(RESULT_HANDLER_RUNS));
	test_eq_u32("the stack is balanced after RETI and RETS", start_sp, WORD(RESULT_END_SP));
	test_eq_u32("RETI stays in the segment 0 of the vector", 0, WORD(RESULT_END_CSP));
}

int main(void) {
	test_start("Core without segmentation");
	test_fetch();
	test_sequence("Instructions in the segment 0", 0);
	test_sequence("Instructions in the segment 6", 6);
	return test_finish();
}
