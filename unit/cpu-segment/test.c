#include "irq.h"
#include "kernels.h"
#include "test.h"

#define SEGMENT_SIZE 0x10000UL
#define ENTRY_OFFSET 0xFFF0
#define LAST_OFFSET 0xFFFE
#define RUNS 10
#define WORD(address) (*(volatile uint16_t __huge *) (uint32_t) (address))

#define OPCODE_NOP 0x00CC
#define OPCODE_RETS 0x00DB
#define OPCODE_MOV_R4 0xF4E6
#define OPCODE_JMPR(words) (((uint16_t) (words) << 8) | 0x0D)

// The order of the results of the kernels.
struct kernel_results {
	uint16_t start;
	uint16_t csp;
	uint16_t target;
	uint16_t return_mark;
	uint16_t pushed_ip;
	uint16_t pushed_csp;
	uint16_t expected_ip;
};

enum frame_type {
	FRAME_NONE,
	FRAME_CALLS,
	FRAME_TRAP,
	FRAME_INTERRUPT,
};

struct kernel {
	const char *name;
	void (*old_code)(void);
	void (*new_code)(void);
	void (*end)(void);
	uint16_t target;
	uint16_t return_mark;
	enum frame_type frame;
};

struct boundary {
	const char *name;
	uint16_t segment;
};

typedef uint16_t (*code_t)(void);

void jmpr_old(void);
void jmpr_new(void);
void jmpa_old(void);
void jmpa_new(void);
void callr_old(void);
void callr_new(void);
void calla_old(void);
void calla_new(void);
void calls_old(void);
void calls_new(void);
void trap_old(void);
void trap_new(void);
void interrupt_old(void);
void interrupt_new(void);
void kernels_end(void);
void handle_trap(void);

static const struct kernel KERNELS[] = {
	{ "JMPR", jmpr_old, jmpr_new, jmpa_old, MARK_NEW_SEGMENT, 0, FRAME_NONE },
	{ "JMPA", jmpa_old, jmpa_new, callr_old, MARK_OLD_SEGMENT, 0, FRAME_NONE },
	{ "CALLR", callr_old, callr_new, calla_old, MARK_NEW_SEGMENT, MARK_OLD_SEGMENT, FRAME_NONE },
	{ "CALLA", calla_old, calla_new, calls_old, MARK_OLD_SEGMENT, MARK_OLD_SEGMENT, FRAME_NONE },
	{ "CALLS", calls_old, calls_new, trap_old, 0, MARK_OLD_SEGMENT, FRAME_CALLS },
	{ "TRAP", trap_old, trap_new, interrupt_old, 0, MARK_OLD_SEGMENT, FRAME_TRAP },
	{ "interrupt", interrupt_old, interrupt_new, kernels_end, 0, MARK_OLD_SEGMENT, FRAME_INTERRUPT },
};

// The code cannot go from the SRAM to the external RAM: the core hangs, and the manual does not allow it.
static const struct boundary BOUNDARIES[] = {
	{ "SRAM to SRAM", 3 },
	{ "external RAM to external RAM", 5 },
};

static void copy_code(uint32_t address, uint32_t start, uint32_t end) {
	for (uint32_t offset = 0; offset < end - start; offset += 2)
		WORD(address + offset) = WORD(start + offset);
}

static void run_kernel(uint32_t entry, struct kernel_results *results) {
	volatile uint16_t __huge *words = (volatile uint16_t __huge *) RESULTS;
	uint16_t *copy = (uint16_t *) results;
	for (uint16_t index = 0; index < RESULT_WORDS; index++)
		words[index] = 0;
	IRQ_CONTROL(GPT_CAPREL_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	((code_t) entry)();
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(GPT_CAPREL_IRQ) = 0;
	for (uint16_t index = 0; index < sizeof(*results) / 2; index++)
		copy[index] = words[index];
}

static bool is_same(const struct kernel_results *first, const struct kernel_results *second) {
	const uint16_t *first_words = (const uint16_t *) first;
	const uint16_t *second_words = (const uint16_t *) second;
	for (uint16_t index = 0; index < sizeof(*first) / 2; index++) {
		if (first_words[index] != second_words[index])
			return false;
	}
	return true;
}

static void check_kernel(const struct kernel *kernel, uint16_t segment, const struct kernel_results *results) {
	test_eq_u32("the code of the new segment runs", MARK_NEW_SEGMENT, results->start);
	test_eq_u32("CSP keeps the old segment", segment, results->csp);
	test_eq_u32("the segment of the target", kernel->target, results->target);
	test_eq_u32("the segment after the return", kernel->return_mark, results->return_mark);
	if (kernel->frame != FRAME_NONE)
		test_eq_u32("the old CSP is pushed", segment, results->pushed_csp);
	if (kernel->frame == FRAME_CALLS)
		test_eq_u32("the segment is pushed instead of the IP", segment, results->pushed_ip);
	if (kernel->frame == FRAME_TRAP)
		test_eq_u32("the IP of the next instruction is pushed", results->expected_ip, results->pushed_ip);
}

static void test_kernels(uint16_t segment) {
	uint32_t old_address = segment * SEGMENT_SIZE;
	for (uint32_t offset = ENTRY_OFFSET; offset <= LAST_OFFSET; offset += 2)
		WORD(old_address + offset) = OPCODE_NOP;
	for (unsigned int index = 0; index < ARRAY_SIZE(KERNELS); index++) {
		const struct kernel *kernel = &KERNELS[index];
		copy_code(old_address, (uint32_t) kernel->old_code, (uint32_t) kernel->new_code);
		copy_code(old_address + SEGMENT_SIZE, (uint32_t) kernel->new_code, (uint32_t) kernel->end);
		struct kernel_results first;
		uint16_t differences = 0;
		run_kernel(old_address + ENTRY_OFFSET, &first);
		for (uint16_t run = 1; run < RUNS; run++) {
			struct kernel_results next;
			run_kernel(old_address + ENTRY_OFFSET, &next);
			if (!is_same(&first, &next))
				differences++;
		}
		test_category(kernel->name);
		check_kernel(kernel, segment, &first);
		test_eq_u32("all runs give the same", 0, differences);
	}
}

// MOV R4, #mark and RETS.
static void write_mark_code(uint32_t address, uint16_t mark) {
	WORD(address) = OPCODE_MOV_R4;
	WORD(address + 2) = mark;
	WORD(address + 4) = OPCODE_RETS;
}

static void test_instructions(uint16_t segment) {
	uint32_t old_address = segment * SEGMENT_SIZE;
	uint32_t new_address = old_address + SEGMENT_SIZE;
	WORD(old_address + LAST_OFFSET) = OPCODE_MOV_R4;
	WORD(old_address) = MARK_OLD_SEGMENT;
	WORD(old_address + 2) = OPCODE_RETS;
	WORD(new_address) = MARK_NEW_SEGMENT;
	WORD(new_address + 2) = OPCODE_RETS;
	uint16_t split = ((code_t) (old_address + ENTRY_OFFSET))();

	write_mark_code(old_address + 2, MARK_OLD_SEGMENT);
	write_mark_code(new_address + 2, MARK_NEW_SEGMENT);
	WORD(old_address + LAST_OFFSET - 2) = OPCODE_JMPR(2);
	uint16_t forward = ((code_t) (old_address + LAST_OFFSET - 2))();

	write_mark_code(old_address + ENTRY_OFFSET, MARK_OLD_SEGMENT);
	write_mark_code(new_address + ENTRY_OFFSET, MARK_NEW_SEGMENT);
	WORD(new_address + 2) = OPCODE_JMPR(-10);
	uint16_t backward = ((code_t) (new_address + 2))();

	test_category("Instructions at the boundary");
	test_eq_u32("the second word of an instruction comes from the new segment", MARK_NEW_SEGMENT, split);
	test_eq_u32("JMPR forward stays in its segment", MARK_OLD_SEGMENT, forward);
	test_eq_u32("JMPR backward stays in its segment", MARK_NEW_SEGMENT, backward);
}

int main(void) {
	test_start("Segment boundary");
	irq_set_handler(TEST_TRAP, handle_trap);
	irq_set_handler(GPT_CAPREL_IRQ, handle_trap);
	for (unsigned int index = 0; index < ARRAY_SIZE(BOUNDARIES); index++) {
		test_category(BOUNDARIES[index].name);
		test_kernels(BOUNDARIES[index].segment);
		test_instructions(BOUNDARIES[index].segment);
	}
	return test_finish();
}
