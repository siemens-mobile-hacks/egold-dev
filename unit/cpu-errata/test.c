#include "irq.h"
#include "kernels.h"
#include "pec.h"
#include "test.h"

#define WORD(address) (*(volatile uint16_t __huge *) (uint32_t) (address))
#define PAGE_SHIFT 14
#define PAGE_MASK 0x3FFF
#define BIT_WORD 0xFD00
#define BIT_MASK BIT(5)

// The handler for the RETI test is written here, in the SRAM.
#define HANDLER_ADDRESS 0x40000UL
#define HANDLER_MAX_NOPS 5
#define OPCODE_NOP 0x00CC
#define OPCODE_RETI 0x88FB
#define OPCODE_BSET_REQUEST(irq) (0x807F | (((uint16_t) &IRQ_CONTROL(irq) & 0xFF) << 7))

#define IRQ_ENABLED(level) (ITC_IC_IE | ((level) << ITC_IC_ILVL_SHIFT))
#define CODE_AREA 0x40000UL
#define CODE_POSITIONS 256
#define FLAGS_WORDS 10
#define BOUNDARIES 3
// IC34 and IC48 have the same number in the areas SFR and ESFR. The values keep IE clear.
#define SFR_VALUE 0x11
#define ESFR_VALUE 0x22
// R4 of the register bank of start.S.
#define R4_ADDRESS 0xFB08

typedef uint16_t (*flags_t)(uint32_t dividend, uint16_t divisor);
typedef uint32_t (*divide_t)(uint32_t dividend, uint16_t divisor);
typedef uint16_t (*kernel_t)(void);
typedef uint32_t (*boundary_t)(void);

struct extend_case {
	const char *name;
	kernel_t kernel;
	uint16_t expected;
};

struct boundary_case {
	const char *name;
	boundary_t kernel;
	uint16_t expected;
};

struct loop_case {
	const char *name;
	kernel_t kernel;
};

struct level_pair {
	uint8_t first;
	uint8_t second;
};

uint32_t divide_0(uint32_t dividend, uint16_t divisor);
uint32_t divide_1(uint32_t dividend, uint16_t divisor);
uint32_t divide_2(uint32_t dividend, uint16_t divisor);
uint32_t divide_3(uint32_t dividend, uint16_t divisor);
uint32_t divide_4(uint32_t dividend, uint16_t divisor);
uint32_t divide_5(uint32_t dividend, uint16_t divisor);
void handle_with_division(void);
uint16_t flags_0(uint32_t dividend, uint16_t divisor);
uint16_t flags_1(uint32_t dividend, uint16_t divisor);
uint16_t bit_jbc(void);
uint16_t bit_jnbs(void);
uint16_t lock_no_jump(void);
uint16_t lock_first_jump(void);
uint16_t lock_last_jump(void);
uint16_t lock_both_jumps(void);
uint16_t lock_last_jump_extr(void);
uint16_t lock_jbc_first(void);
uint16_t lock_jbc_last(void);
uint16_t lock_jnbs_first(void);
uint16_t lock_jnbs_last(void);
uint16_t lock_calla_first(void);
uint16_t lock_calla_last(void);
uint16_t lock_calli_first(void);
uint16_t lock_calli_last(void);
uint16_t lock_many_jumps(void);
void handle_lock(void);
uint32_t boundary_nothing_extp(void);
uint32_t boundary_nothing_exts(void);
uint32_t boundary_nothing_extr(void);
uint32_t boundary_interrupt_extp(void);
uint32_t boundary_interrupt_exts(void);
uint32_t boundary_interrupt_extr(void);
uint32_t boundary_trap_extp(void);
uint32_t boundary_trap_exts(void);
uint32_t boundary_trap_extr(void);
void handle_overflow_request(void);
uint16_t extend_interrupted(void);
void handle_with_read(void);
uint16_t extend_jb_taken(void);
uint16_t extend_jb_not_taken(void);
uint16_t extend_jnb_taken(void);
uint16_t extend_jmpr_taken(void);
uint16_t extend_jmpr_always(void);
uint16_t trap_psw_0(void);
uint16_t trap_psw_1(void);
uint16_t trap_psw_2(void);
uint16_t trap_psw_3(void);
uint16_t trap_psw_4(void);
uint16_t trap_psw_5(void);
uint16_t trap_sp_0(void);
uint16_t trap_sp_1(void);
uint16_t trap_sp_2(void);
uint16_t trap_sp_3(void);
uint16_t trap_sp_4(void);
uint16_t trap_sp_5(void);
uint16_t count_after_request(void);
uint16_t loop_jmpr(void);
uint16_t loop_jb(void);
uint16_t loop_jmpa(void);
uint16_t loop_call(void);

static const divide_t DIVISIONS[] = { divide_0, divide_1, divide_2, divide_3, divide_4, divide_5 };
static const uint32_t DIVIDENDS[] = { 1000001UL, (uint32_t) -1000001L, 0x0000FFFFUL, 0x0001FFFFUL };
static const uint16_t DIVISORS[] = { 100, (uint16_t) -100 };
static const uint16_t BIT_PATTERNS[] = { 0x0000, 0x0020, 0xA5A5, 0xFFFF, 0xFFDF, 0x5A5A };

static const struct extend_case LOCK_CASES[] = {
	{ "a taken JBC first", lock_jbc_first, 1 },
	{ "a taken JBC last", lock_jbc_last, 0 },
	{ "a taken JNBS first", lock_jnbs_first, 1 },
	{ "a taken JNBS last", lock_jnbs_last, 0 },
	{ "a taken CALLA first", lock_calla_first, 1 },
	{ "a taken CALLA last", lock_calla_last, 1 },
	{ "a taken CALLI first", lock_calli_first, 1 },
	{ "a taken CALLI last", lock_calli_last, 1 },
	{ "100 taken JB", lock_many_jumps, 1 },
};

static const struct boundary_case JUMP_CASES[] = {
	{ "EXTP goes on after a taken JB", boundary_nothing_extp, 0x2222 },
	{ "EXTS goes on after a taken JB", boundary_nothing_exts, 0x2222 },
	{ "a taken JB ends EXTR", boundary_nothing_extr, SFR_VALUE },
};

static const struct boundary_case INTERRUPT_CASES[] = {
	{ "an interrupt ends EXTP", boundary_interrupt_extp, 0x1111 },
	{ "an interrupt ends EXTS", boundary_interrupt_exts, 0x1111 },
	{ "an interrupt ends EXTR", boundary_interrupt_extr, SFR_VALUE },
};

static const struct boundary_case TRANSFER_CASES[] = {
	{ "EXTP goes on after a PEC transfer", boundary_interrupt_extp, 0x2222 },
	{ "EXTS goes on after a PEC transfer", boundary_interrupt_exts, 0x2222 },
	{ "a taken JB ends EXTR before a PEC transfer", boundary_interrupt_extr, SFR_VALUE },
};

static const struct boundary_case TRAP_CASES[] = {
	{ "a class A trap ends EXTP", boundary_trap_extp, 0x1111 },
	{ "a class A trap ends EXTS", boundary_trap_exts, 0x1111 },
	{ "a class A trap ends EXTR", boundary_trap_extr, SFR_VALUE },
};

static const struct extend_case EXTEND_CASES[] = {
	{ "a taken JB leaves EXTP active for its target", extend_jb_taken, 0x2222 },
	{ "a taken JNB leaves EXTP active for its target", extend_jnb_taken, 0x2222 },
	{ "a JB that is not taken ends EXTP", extend_jb_not_taken, 0x1111 },
	{ "a taken conditional JMPR ends EXTP", extend_jmpr_taken, 0x1111 },
	{ "an unconditional JMPR ends EXTP", extend_jmpr_always, 0x1111 },
};

static const kernel_t TRAPS[] = {
	trap_psw_0, trap_psw_1, trap_psw_2, trap_psw_3, trap_psw_4, trap_psw_5,
	trap_sp_0, trap_sp_1, trap_sp_2, trap_sp_3, trap_sp_4, trap_sp_5,
};

// The finished handler has the level 5.
static const struct level_pair LEVEL_PAIRS[] = { { 6, 4 }, { 4, 6 }, { 6, 7 }, { 7, 6 }, { 4, 3 }, { 3, 4 } };

static const struct loop_case LOOP_CASES[] = {
	{ "JMPR to the instruction after JMPR", loop_jmpr },
	{ "JB to the instruction after JMPR", loop_jb },
	{ "JMPA to the instruction after JMPA", loop_jmpa },
	{ "JMPR in a repeated subroutine", loop_call },
};

static volatile uint16_t capture_count;
static volatile uint16_t t3_count;
static volatile uint16_t t4_count;
static volatile uint16_t trap_count;

__attribute__((interrupt(GPT_CAPREL_IRQ))) static void handle_capture(void) {
	capture_count++;
}

__attribute__((interrupt(GPT_T3_IRQ))) static void handle_t3(void) {
	t3_count++;
}

__attribute__((interrupt(GPT_T4_IRQ))) static void handle_t4(void) {
	t4_count++;
}

__attribute__((interrupt(TEST_TRAP))) static void handle_trap(void) {
	trap_count++;
}

// CR105893: a division in the handler breaks the interrupted division.
static void test_interrupted_division(void) {
	test_category("Interrupted division, CR105893");
	uint16_t wrong = 0;
	uint16_t interrupted = 0;
	irq_set_handler(GPT_T4_IRQ, handle_with_division);
	for (unsigned int index = 0; index < ARRAY_SIZE(DIVIDENDS) * ARRAY_SIZE(DIVISORS); index++) {
		uint32_t dividend = DIVIDENDS[index / ARRAY_SIZE(DIVISORS)];
		uint16_t divisor = DIVISORS[index % ARRAY_SIZE(DIVISORS)];
		IRQ_CONTROL(GPT_T4_IRQ) = 0;
		uint32_t expected = divide_0(dividend, divisor);
		for (unsigned int gap = 0; gap < ARRAY_SIZE(DIVISIONS); gap++) {
			WORD(SAVED_MDC) = 0;
			IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(5);
			CORE_PSW |= CORE_PSW_IEN;
			uint32_t result = DIVISIONS[gap](dividend, divisor);
			test_settle();
			CORE_PSW &= ~CORE_PSW_IEN;
			if (result != expected)
				wrong++;
			if (WORD(SAVED_MDC) & CORE_MDC_STEPS)
				interrupted++;
		}
	}
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	// QEMU runs a division as one step: a check for requests inside of it would slow down every division.
	// The interrupt comes after the division there.
	if (test_is_qemu()) {
		test_skip("the interrupt comes inside a division", "QEMU runs MUL and DIV at once");
	} else {
		test_check("the interrupt comes inside a division", interrupted > 0);
	}
	test_eq_u32("no result changes", 0, wrong);
}

// Counts the addresses in the on-chip SRAM where V stays clear.
static uint16_t count_clear_flags(uint32_t dividend, uint16_t divisor) {
	uint16_t clear = 0;
	for (uint16_t position = 0; position < CODE_POSITIONS; position++) {
		uint32_t address = CODE_AREA + 2 * position;
		volatile uint16_t __huge *to = (volatile uint16_t __huge *) address;
		const uint16_t __huge *from = (const uint16_t __huge *) (uint32_t) flags_0;
		for (uint16_t word = 0; word < FLAGS_WORDS; word++)
			to[word] = from[word];
		if (!(((flags_t) address)(dividend, divisor) & CORE_PSW_V))
			clear++;
	}
	return clear;
}

// CR108309: V is wrong when MDL is read right after a signed division.
static void test_division_flags(void) {
	test_category("Flags after a division, CR108309");
	uint16_t positive = flags_0(1000001UL, 100);
	uint16_t negative = flags_0(1000001UL, (uint16_t) -100);
	uint16_t paused = flags_1(1000001UL, (uint16_t) -100);
	test_eq_u32("V is clear with a positive result", 0, positive & CORE_PSW_V);
	test_eq_u32("V is wrongly set with a negative result", CORE_PSW_V, negative & CORE_PSW_V);
	test_eq_u32("V is clear after a NOP", 0, paused & CORE_PSW_V);
	test_eq_u32("V is wrongly set at every address", 0, count_clear_flags(1000001UL, (uint16_t) -100));
}

// CR105981: JBC and JNBS write wrong data to the internal RAM.
static void test_bit_jumps(void) {
	test_category("JBC and JNBS in the internal RAM, CR105981");
	uint16_t saved = WORD(BIT_WORD);
	uint16_t wrong = 0;
	for (unsigned int index = 0; index < ARRAY_SIZE(BIT_PATTERNS); index++) {
		uint16_t pattern = BIT_PATTERNS[index];
		bool is_set = pattern & BIT_MASK;
		WORD(BIT_WORD) = pattern;
		if (bit_jbc() != is_set || WORD(BIT_WORD) != (pattern & ~BIT_MASK))
			wrong++;
		WORD(BIT_WORD) = pattern;
		if (bit_jnbs() == is_set || WORD(BIT_WORD) != (pattern | BIT_MASK))
			wrong++;
	}
	WORD(BIT_WORD) = saved;
	test_eq_u32("all jumps and results are right", 0, wrong);
}

// CR107092 also holds the requests longer, except when the jump is the last instruction of the sequence.
static void test_locks(void) {
	test_category("Requests in a sequence with jumps, CR107092");
	irq_set_handler(GPT_T4_IRQ, handle_lock);
	IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(1);
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	test_eq_u32("ATOMIC without a jump", 0, lock_no_jump());
	test_eq_u32("a taken JB first", 1, lock_first_jump());
	test_eq_u32("a taken JB last", 0, lock_last_jump());
	test_eq_u32("two taken JB", 2, lock_both_jumps());
	test_eq_u32("EXTR with a taken JB last", 0, lock_last_jump_extr());
	for (unsigned int index = 0; index < ARRAY_SIZE(LOCK_CASES); index++)
		test_eq_u32(LOCK_CASES[index].name, LOCK_CASES[index].expected, LOCK_CASES[index].kernel());
	CORE_PSW &= ~CORE_PSW_IEN;
	test_settle();
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
}

static void run_boundaries(const struct boundary_case *cases) {
	for (uint16_t index = 0; index < BOUNDARIES; index++) {
		uint32_t values = cases[index].kernel();
		test_eq_u32("the service comes before the target", BEFORE_TARGET, values >> 16);
		test_eq_u32(cases[index].name, cases[index].expected, values & 0xFFFF);
	}
}

static void test_boundaries(void) {
	test_category("Services between the last jump and its target");
	ITC_IC34 = SFR_VALUE;
	ITC_IC48 = ESFR_VALUE;
	WORD(SCRATCH) = 0x1111;
	WORD(((uint32_t) OTHER_PAGE << PAGE_SHIFT) + (SCRATCH & PAGE_MASK)) = 0x2222;
	WORD(((uint32_t) OTHER_SEGMENT << 16) + SCRATCH) = 0x2222;

	for (uint16_t index = 0; index < BOUNDARIES; index++)
		test_eq_u32(JUMP_CASES[index].name, JUMP_CASES[index].expected, JUMP_CASES[index].kernel());

	irq_set_handler(GPT_T4_IRQ, handle_lock);
	IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(1);
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	run_boundaries(INTERRUPT_CASES);

	PEC_POINTERS[0].source = R4_ADDRESS;
	PEC_POINTERS[0].destination = R4_ADDRESS + 2;
	PEC_PECSN0_0 = 0;
	PEC_PECC0_0 = PEC_PECC0__COUNT;
	IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(14);
	run_boundaries(TRANSFER_CASES);
	CORE_PSW &= ~CORE_PSW_IEN;
	test_settle();
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	PEC_PECC0_0 = 0;

	irq_set_handler(TRAP_STACK_OVERFLOW, handle_overflow_request);
	run_boundaries(TRAP_CASES);
	test_install_trap_handlers();
	ITC_IC34 = 0;
	ITC_IC48 = 0;
}

// CR107092: a taken conditional jump does not end an EXTx sequence.
static void test_extend_sequences(void) {
	test_category("Jump out of EXTP, CR107092");
	WORD(SCRATCH) = 0x1111;
	WORD(((uint32_t) OTHER_PAGE << PAGE_SHIFT) + (SCRATCH & PAGE_MASK)) = 0x2222;
	for (unsigned int index = 0; index < ARRAY_SIZE(EXTEND_CASES); index++)
		test_eq_u32(EXTEND_CASES[index].name, EXTEND_CASES[index].expected, EXTEND_CASES[index].kernel());

	irq_set_handler(GPT_T4_IRQ, handle_with_read);
	IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(1);
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	uint16_t handler_value = extend_interrupted();
	CORE_PSW &= ~CORE_PSW_IEN;
	test_settle();
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	test_eq_u32("the handler does not use the page of EXTP", 0x1111, handler_value);
}

// CR105619: a cancelled TRAP repeats the last interrupt.
static void test_cancelled_trap(void) {
	test_category("TRAP together with a request, CR105619");
	uint16_t wrong = 0;
	irq_set_handler(GPT_CAPREL_IRQ, handle_capture);
	irq_set_handler(GPT_T4_IRQ, handle_t4);
	irq_set_handler(TEST_TRAP, handle_trap);
	for (unsigned int index = 0; index < ARRAY_SIZE(TRAPS); index++) {
		capture_count = 0;
		t4_count = 0;
		trap_count = 0;
		IRQ_CONTROL(GPT_CAPREL_IRQ) = IRQ_ENABLED(5);
		IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(6);
		CORE_PSW |= CORE_PSW_IEN;
		count_after_request();
		uint16_t instructions = TRAPS[index]();
		test_settle();
		CORE_PSW &= ~CORE_PSW_IEN;
		if (instructions != 4 || capture_count != 1 || t4_count != 1 || trap_count != 1)
			wrong++;
	}
	test_eq_u32("every handler runs one time", 0, wrong);
}

// BSET T4IR, NOPs, BSET T3IR, NOPs, RETI.
static void write_handler(uint16_t middle_nops, uint16_t last_nops) {
	volatile uint16_t __huge *code = (volatile uint16_t __huge *) HANDLER_ADDRESS;
	*code++ = OPCODE_BSET_REQUEST(GPT_T4_IRQ);
	for (uint16_t index = 0; index < middle_nops; index++)
		*code++ = OPCODE_NOP;
	*code++ = OPCODE_BSET_REQUEST(GPT_T3_IRQ);
	for (uint16_t index = 0; index < last_nops; index++)
		*code++ = OPCODE_NOP;
	*code++ = OPCODE_RETI;
	*code++ = OPCODE_NOP;
	*code = OPCODE_NOP;
}

static bool is_every_request_served(const struct level_pair *levels) {
	t3_count = 0;
	t4_count = 0;
	IRQ_CONTROL(GPT_CAPREL_IRQ) = IRQ_ENABLED(5);
	IRQ_CONTROL(GPT_T4_IRQ) = IRQ_ENABLED(levels->first);
	IRQ_CONTROL(GPT_T3_IRQ) = IRQ_ENABLED(levels->second);
	CORE_PSW |= CORE_PSW_IEN;
	uint16_t instructions = count_after_request();
	test_settle();
	CORE_PSW &= ~CORE_PSW_IEN;
	return instructions == COUNTED_INSTRUCTIONS && t3_count == 1 && t4_count == 1;
}

// CR108342: one of two requests during RETI gets lost.
static void test_requests_during_reti(void) {
	test_category("Two requests during RETI, CR108342");
	uint16_t lost = 0;
	irq_set_handler(GPT_CAPREL_IRQ, (irq_handler_t) HANDLER_ADDRESS);
	irq_set_handler(GPT_T3_IRQ, handle_t3);
	irq_set_handler(GPT_T4_IRQ, handle_t4);
	for (unsigned int index = 0; index < ARRAY_SIZE(LEVEL_PAIRS); index++) {
		for (uint16_t middle_nops = 0; middle_nops <= HANDLER_MAX_NOPS; middle_nops++) {
			for (uint16_t last_nops = 0; last_nops <= HANDLER_MAX_NOPS; last_nops++) {
				write_handler(middle_nops, last_nops);
				if (!is_every_request_served(&LEVEL_PAIRS[index]))
					lost++;
			}
		}
	}
	test_eq_u32("no request is lost", 0, lost);
}

// CR108400: a jump that is not taken breaks the program flow.
static void test_jump_cache(void) {
	test_category("Jumps that are not taken, CR108400");
	for (unsigned int index = 0; index < ARRAY_SIZE(LOOP_CASES); index++)
		test_eq_u32(LOOP_CASES[index].name, LOOPS, LOOP_CASES[index].kernel());
}

int main(void) {
	test_start("Core errata");
	test_interrupted_division();
	test_division_flags();
	test_bit_jumps();
	test_locks();
	test_boundaries();
	test_extend_sequences();
	test_cancelled_trap();
	test_requests_during_reti();
	test_jump_cache();
	return test_finish();
}
