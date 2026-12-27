#include "kernels.h"
#include "test.h"

#define PAGE_SIZE 0x4000UL
#define MARKS 3
#define WORD(address) (*(volatile uint16_t __huge *) (uint32_t) (address))

struct stack_case {
	const char *name;
	uint16_t size;
	uint16_t sp;
	uint16_t addresses[MARKS];
};

struct memory_range {
	uint16_t start;
	uint16_t end;
};

uint16_t read_after_cp_0(void);
uint16_t read_after_cp_1(void);
uint16_t read_after_cp_2(void);
uint16_t read_after_dpp_0(void);
uint16_t read_after_dpp_1(void);
uint16_t pop_after_sp(void);
uint16_t switch_with_scxt(void);
uint16_t push_marks(uint16_t stack_size, uint16_t sp);
uint16_t read_over_64k(void);
uint16_t read_second_with_exts(void);
void set_lowest_bit(void);

// The third PUSH crosses the lower end of the physical stack.
static const struct stack_case STACK_CASES[] = {
	{ "32 words", CORE_SYSCON_STKSZ_WORDS32, 0xFBC4, { 0xFBC2, 0xFBC0, 0xFBFE } },
	{ "64 words", CORE_SYSCON_STKSZ_WORDS64, 0xFB84, { 0xFB82, 0xFB80, 0xFBFE } },
	{ "128 words", CORE_SYSCON_STKSZ_WORDS128, 0xFB04, { PUSHED_R1, PUSHED_R0, 0xFBFE } },
	{ "256 words", CORE_SYSCON_STKSZ_WORDS256, 0xFA04, { 0xFA02, 0xFA00, 0xFBFE } },
	{ "512 words", CORE_SYSCON_STKSZ_WORDS512, 0xFC04, { 0xF802, 0xF800, 0xFBFE } },
	{ "linear", CORE_SYSCON_STKSZ_LINEAR, 0xFC04, { 0xFC02, 0xFC00, 0xFBFE } },
	{ "32 words, SP outside the physical stack", CORE_SYSCON_STKSZ_WORDS32, 0xFC04, { 0xFBC2, 0xFBC0, 0xFBFE } },
};

// The stack and the register bank of start.S are between the ranges.
static const struct memory_range INTERNAL_RAM[] = {
	{ 0xF600, 0xF9C0 },
	{ 0xFA00, 0xFB00 },
	{ 0xFB20, 0xFE00 },
};

static void test_pointer_delays(void) {
	test_category("Instructions after the write of a pointer");
	WORD(OTHER_BANK + 2) = NEW_VALUE;
	test_eq_u32("CP: the next instruction uses the old bank", OLD_VALUE, read_after_cp_0());
	test_eq_u32("CP: the second instruction uses the old bank", OLD_VALUE, read_after_cp_1());
	test_eq_u32("CP: the third instruction uses the new bank", NEW_VALUE, read_after_cp_2());
	WORD(OLD_PAGE * PAGE_SIZE) = OLD_VALUE;
	WORD(NEW_PAGE * PAGE_SIZE) = NEW_VALUE;
	test_eq_u32("DPP2: the next instruction uses the old page", OLD_VALUE, read_after_dpp_0());
	test_eq_u32("DPP2: the second instruction uses the new page", NEW_VALUE, read_after_dpp_1());
	test_eq_u32("SP: the next POP uses the new stack", NEW_VALUE, pop_after_sp());
	WORD(OTHER_BANK + 2) = NEW_VALUE;
	test_eq_u32("SCXT switches the bank and POP restores it", NEW_VALUE, switch_with_scxt());
}

static void test_stack_size(void) {
	test_category("Physical stack");
	for (unsigned int index = 0; index < ARRAY_SIZE(STACK_CASES); index++) {
		const struct stack_case *stack = &STACK_CASES[index];
		uint16_t saved[MARKS];
		for (uint16_t mark = 0; mark < MARKS; mark++) {
			saved[mark] = WORD(stack->addresses[mark]);
			WORD(stack->addresses[mark]) = 0;
		}
		uint16_t sp = push_marks(stack->size, stack->sp);
		uint16_t values[MARKS];
		for (uint16_t mark = 0; mark < MARKS; mark++) {
			values[mark] = WORD(stack->addresses[mark]);
			WORD(stack->addresses[mark]) = saved[mark];
		}
		test_category(stack->name);
		test_eq_u32("SP counts without a wrap", stack->sp - 2 * MARKS, sp);
		test_eq_u32("the first word", STACK_MARK + 1, values[0]);
		test_eq_u32("the last word of the physical stack", STACK_MARK + 2, values[1]);
		test_eq_u32("the next word is at the other end", STACK_MARK + 3, values[2]);
	}
}

static bool is_memory(uint16_t address) {
	uint16_t saved = WORD(address);
	WORD(address) = 0xA5C3;
	bool is_written = WORD(address) == 0xA5C3;
	WORD(address) = 0x5A3C;
	is_written &= WORD(address) == 0x5A3C;
	WORD(address) = saved;
	return is_written;
}

static bool is_mirrored(uint16_t address, uint16_t mirror) {
	uint16_t saved = WORD(address);
	WORD(address) = 0x3377;
	bool is_same = WORD(mirror) == 0x3377;
	WORD(address) = 0x7733;
	is_same &= WORD(mirror) == 0x7733;
	WORD(address) = saved;
	return is_same;
}

static void test_internal_ram(void) {
	test_category("Internal RAM");
	bool is_complete = true;
	for (unsigned int index = 0; index < ARRAY_SIZE(INTERNAL_RAM); index++) {
		for (uint16_t address = INTERNAL_RAM[index].start; address < INTERNAL_RAM[index].end; address += 2)
			is_complete &= is_memory(address);
	}
	test_check("F600-FDFF is RAM", is_complete);
	test_check("F200 is the word at FA00", is_mirrored(0xFA00, 0xF200));
	test_check("F5FE is the word at FDFE", is_mirrored(0xFDFE, 0xF5FE));
	uint16_t saved = WORD(0xFD00);
	WORD(0xFD00) = 0;
	set_lowest_bit();
	test_eq_u32("the bit-addressable part starts at FD00", 1, WORD(0xFD00));
	WORD(0xFD00) = saved;
}

static void test_address_limits(void) {
	test_category("Addresses over the end of a segment");
	uint16_t saved = WORD(0x1102);
	WORD(0x1102) = NEW_VALUE;
	test_eq_u32("[Rn+#data16] wraps to the address 0", NEW_VALUE, read_over_64k());
	WORD(0x1102) = saved;
	WORD(0x50000) = OLD_VALUE;
	WORD(0x60000) = NEW_VALUE;
	test_eq_u32("[Rn+] stays in the segment of EXTS", OLD_VALUE, read_second_with_exts());
}

int main(void) {
	test_start("Memory of the core");
	test_pointer_delays();
	test_stack_size();
	test_internal_ram();
	test_address_limits();
	return test_finish();
}
