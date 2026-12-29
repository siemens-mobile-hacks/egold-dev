#include "irq.h"
#include "kernels.h"
#include "test.h"

#define PAGE_SIZE 0x4000UL
#define MARKS 3
#define CODE_AREA 0x40000UL
#define CODE_POSITIONS 256
#define KERNEL_WORDS 20
#define OPCODE_ADD_R4_2 0x4208
#define WORD(address) (*(volatile uint16_t __huge *) (uint32_t) (address))

typedef uint16_t (*kernel_t)(void);
typedef uint16_t (*change_t)(uint16_t offset, uint16_t segment, uint16_t opcode);

struct stack_case {
	const char *name;
	uint16_t size;
	uint16_t sp;
	uint16_t addresses[MARKS];
};

struct bank_case {
	const char *name;
	void (*kernel)(void);
	uint16_t address;
	uint16_t expected;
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
uint16_t change_code(uint16_t offset, uint16_t segment, uint16_t opcode);
void changed_instruction(void);
void change_code_end(void);
uint16_t add_carry_to_code(uint16_t segment);
uint16_t copy_to_register(void);
uint16_t copy_to_code(uint16_t pointer, uint16_t page, uint16_t opcode);
void copied_instruction(void);
uint16_t read_odd_after_cp(void);
uint16_t read_odd_after_dpp(void);
void after_cp_add(void);
void after_cp_add_immediate(void);
void after_cp_cmpi(void);
void after_cp_bmov(void);
void after_cp_store(void);
void after_cp_copy(void);
void after_cp_load_displaced(void);
void after_cp_mulu_first(void);
void after_cp_mulu_second(void);
void after_cp_mul_first(void);
void after_cp_divu(void);
uint16_t pop_after_sp(void);
uint16_t switch_with_scxt(void);
uint16_t load_sp_with_scxt(void);
uint16_t load_pushed_word_with_scxt(void);
uint16_t push_sp(void);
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

__attribute__((interrupt(TRAP_CLASS_B))) static void handle_class_b(void) {
	CORE_TFR = 0;
}

// Counts the addresses in the on-chip SRAM where the instruction after the write of DPP2 uses the new page.
static uint16_t count_new_pages(void) {
	uint16_t count = 0;
	for (uint16_t position = 0; position < CODE_POSITIONS; position++) {
		uint32_t address = CODE_AREA + 2 * position;
		volatile uint16_t __huge *to = (volatile uint16_t __huge *) address;
		const uint16_t __huge *from = (const uint16_t __huge *) (uint32_t) read_after_dpp_0;
		for (uint16_t word = 0; word < KERNEL_WORDS; word++)
			to[word] = from[word];
		if (((kernel_t) address)() != OLD_VALUE)
			count++;
	}
	return count;
}

#define SOURCE_WORD 0xFBB0
#define FIRST_TARGET 0xFBB4
#define OTHER_TARGET 0xFBB8
#define OLD_R4 0xAE7F
#define OLD_R5 0xB1D6
#define NEW_R4 0xA471
#define NEW_R5 0x9F58
#define SOURCE_VALUE 0x5A5A

// The second instruction after the write of CP, or the first one when the name says so.
static const struct bank_case BANK_CASES[] = {
	{ "ADD Rn, Rm changes the new Rn by the old Rm", after_cp_add, OTHER_BANK + 8, (uint16_t) (NEW_R4 + OLD_R5) },
	{ "ADD reg, #data16 changes the old value", after_cp_add_immediate, OTHER_BANK + 8, OLD_R4 + 0x1234 },
	{ "CMPI1 increments the old value", after_cp_cmpi, OTHER_BANK + 8, OLD_R4 + 1 },
	{ "BMOV changes the new word by the old bit", after_cp_bmov, OTHER_BANK + 8, NEW_R4 | BIT(1) },
	{ "MOV [Rm], Rn stores the new Rn at the old pointer", after_cp_store, FIRST_TARGET, NEW_R4 },
	{ "MOV [Rn+], [Rm] writes to the new pointer", after_cp_copy, OTHER_TARGET, SOURCE_VALUE },
	{ "MOV [Rn+], [Rm] advances the new pointer", after_cp_copy, OTHER_BANK + 12, OTHER_TARGET + 2 },
	{ "MOV Rn, [Rm+#data16] first: loads the new Rn", after_cp_load_displaced, OTHER_BANK + 8, SOURCE_VALUE },
	{ "MULU first: low word", after_cp_mulu_first, (uint16_t) &CORE_MDL, 0x205A },
	{ "MULU first: high word", after_cp_mulu_first, (uint16_t) &CORE_MDH, 0x6607 },
	{ "MULU second: low word", after_cp_mulu_second, (uint16_t) &CORE_MDL, 0xB406 },
	{ "MULU second: high word", after_cp_mulu_second, (uint16_t) &CORE_MDH, 0x6663 },
	{ "MUL first: high word", after_cp_mul_first, (uint16_t) &CORE_MDH, 0x22C0 },
	{ "DIVU first: divides by the new Rn", after_cp_divu, (uint16_t) &CORE_MDH, 0xFFFF - NEW_R5 },
};

static void fill_banks(void) {
	WORD(FIRST_BANK + 8) = OLD_R4;
	WORD(FIRST_BANK + 10) = OLD_R5;
	WORD(FIRST_BANK + 12) = FIRST_TARGET;
	WORD(FIRST_BANK + 14) = SOURCE_WORD;
	WORD(OTHER_BANK + 8) = NEW_R4;
	WORD(OTHER_BANK + 10) = NEW_R5;
	WORD(OTHER_BANK + 12) = OTHER_TARGET;
	WORD(OTHER_BANK + 14) = SOURCE_WORD;
	WORD(SOURCE_WORD) = SOURCE_VALUE;
	WORD(FIRST_TARGET) = 0;
	WORD(OTHER_TARGET) = 0;
	WORD(FIRST_TARGET + 2) = SOURCE_VALUE;
	CORE_MDL = 0xFFFF;
	CORE_MDH = 0;
}

static void test_banks(void) {
	test_category("Operands after the write of CP");
	for (unsigned int index = 0; index < ARRAY_SIZE(BANK_CASES); index++) {
		const struct bank_case *bank = &BANK_CASES[index];
		fill_banks();
		bank->kernel();
		test_eq_u32(bank->name, bank->expected, WORD(bank->address));
	}
}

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
	test_eq_u32("DPP2: the old page at every address of the code", 0, count_new_pages());

	irq_set_handler(TRAP_CLASS_B, handle_class_b);
	test_eq_u32("CP: an odd word is read with the old bank", OLD_VALUE & 0xFF, read_odd_after_cp());
	test_eq_u32("DPP2: an odd word is read from the old page", OLD_VALUE & 0xFF, read_odd_after_dpp());
	test_install_trap_handlers();

	test_eq_u32("SP: the next POP uses the new stack", NEW_VALUE, pop_after_sp());
	WORD(OTHER_BANK + 2) = NEW_VALUE;
	test_eq_u32("SCXT switches the bank and POP restores it", NEW_VALUE, switch_with_scxt());
	test_eq_u32("SCXT loads SP as it is after the push", 2, load_sp_with_scxt());
	test_eq_u32("SCXT loads a word as it is before the push", OLD_VALUE, load_pushed_word_with_scxt());
	test_eq_u32("PUSH SP stores the SP before the push", 0, push_sp());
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

// The core has fetched the next words before the store, so the changed instruction is farther.
static void test_changed_code(void) {
	test_category("Code that changes itself");
	uint32_t code = (uint32_t) change_code;
	uint32_t target = (uint32_t) changed_instruction;
	uint16_t size = (uint32_t) change_code_end - code;
	for (uint16_t offset = 0; offset < size; offset += 2)
		WORD(CODE_AREA + offset) = WORD(code + offset);
	test_eq_u32("external RAM: the new instruction runs", 2, change_code(target, target >> 16, OPCODE_ADD_R4_2));
	uint32_t copy = CODE_AREA + (target - code);
	test_eq_u32("on-chip SRAM: the new instruction runs", 2,
		((change_t) CODE_AREA)(copy, copy >> 16, OPCODE_ADD_R4_2));

	test_eq_u32("ADDCB to the code adds the carry once", 2, add_carry_to_code((uint32_t) add_carry_to_code >> 16));
	test_eq_u32("MOV [Rn+], [Rm] to an SFR advances Rn once", (uint16_t) &CORE_MDL + 2, copy_to_register());
	target = (uint32_t) copied_instruction;
	uint16_t pointer = 0x8000 | (target % PAGE_SIZE);
	test_eq_u32("MOV [Rn+], [Rm] changes the code and advances Rn once", pointer + 2 + 2,
		copy_to_code(pointer, target / PAGE_SIZE, OPCODE_ADD_R4_2));
}

int main(void) {
	test_start("Memory of the core");
	test_pointer_delays();
	test_banks();
	test_changed_code();
	test_stack_size();
	test_internal_ram();
	test_address_limits();
	return test_finish();
}
