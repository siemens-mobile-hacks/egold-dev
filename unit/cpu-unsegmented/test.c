#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

#define SEGMENT_SIZE 0x10000UL
#define WORD(address) (*(volatile uint16_t __huge *) (uint32_t) (address))

#define SEGMENTS 7
#define FIRST_SRAM_SEGMENT 1
#define LAST_SRAM_SEGMENT 4
#define RAM_SIZE 0x200000UL
#define RGSZ_4M 10
#define LOW_HALF 0x6000
#define HIGH_HALF 0xA800
#define SRAM(segment) (0x1000 | (segment))
#define EXTERNAL(segment) (0x2000 | (segment))

struct source_case {
	const char *name;
	uint16_t offset;
	uint16_t sources[SEGMENTS];
};

typedef uint16_t (*fetch_t)(uint16_t syscon);
typedef void (*sequence_t)(uint16_t syscon);

uint16_t fetch_segment_0(uint16_t syscon);
uint16_t fetch_segment_1(uint16_t syscon);
uint16_t fetch_source(uint16_t syscon);
void fetched_mark(void);
void fetch_source_end(void);
void run_sequence(uint16_t syscon);
void handle_trap(void);
void kernels_end(void);

// The SRAM is one segment higher and wraps after the segment 4.
static const struct source_case SOURCE_CASES[] = {
	{ "Low half of a segment", LOW_HALF, {
		SRAM(1), EXTERNAL(1), SRAM(3), SRAM(4), SRAM(1), EXTERNAL(5), EXTERNAL(6),
	} },
	{ "High half of a segment", HIGH_HALF, {
		EXTERNAL(0), SRAM(2), SRAM(3), SRAM(4), SRAM(1), EXTERNAL(5), EXTERNAL(6),
	} },
};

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

static uint16_t set_window(uint16_t size_code) {
	volatile uint16_t __sfr *window = (EBU_BUSCON1_1 & EBU_BUSCON1__BUSACT) ? &EBU_ADDRSEL1_1 : &EBU_ADDRSEL1_0;
	uint16_t saved = *window & EBU_ADDRSEL1__RGSZ;
	*window = (*window & ~EBU_ADDRSEL1__RGSZ) | size_code;
	return saved;
}

static void copy_source(uint32_t address, uint16_t mark) {
	copy_code(address, (uint32_t) fetch_source, (uint32_t) fetch_source_end);
	WORD(address + (uint32_t) fetched_mark - (uint32_t) fetch_source) = mark;
}

// The external RAM is always visible 2 MiB higher, also under the SRAM.
static void test_sources(void) {
	uint16_t saved = set_window(RGSZ_4M);
	for (unsigned int index = 0; index < ARRAY_SIZE(SOURCE_CASES); index++) {
		const struct source_case *source = &SOURCE_CASES[index];
		for (uint16_t segment = 0; segment < SEGMENTS; segment++) {
			uint32_t address = segment * SEGMENT_SIZE + source->offset;
			copy_source(address + RAM_SIZE, EXTERNAL(segment));
			if (segment >= FIRST_SRAM_SEGMENT && segment <= LAST_SRAM_SEGMENT)
				copy_source(address, SRAM(segment));
		}
	}
	for (unsigned int index = 0; index < ARRAY_SIZE(SOURCE_CASES); index++) {
		const struct source_case *source = &SOURCE_CASES[index];
		test_category(source->name);
		for (uint16_t segment = 0; segment < SEGMENTS; segment++) {
			uint32_t address = segment * SEGMENT_SIZE + source->offset;
			uint16_t mark = ((fetch_t) address)(CORE_SYSCON | CORE_SYSCON_SGTDIS);
			printf("# segment %u\n", segment);
			test_eq_u32("the memory that the code comes from", source->sources[segment], mark);
		}
	}
	set_window(saved);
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
	test_sources();
	return test_finish();
}
