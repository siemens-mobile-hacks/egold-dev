#include "access.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define BYTE(address) (*(volatile uint8_t __huge *) (address))
#define WORD(address) (*(volatile uint16_t __huge *) (address))
#define XBUS_RAM_WINDOW 0x0E82
#define XBUS_RAM_SIZE 0x400
#define LARGE_WINDOW 0xC0000
#define LARGE_WINDOW_SELECT 0xC006
#define LARGE_WINDOW_REPEATS 16

struct access_case {
	const char *name;
	uint32_t address;
	uint16_t after_low_byte;
	uint16_t after_high_byte;
};

struct odd_word_case {
	const char *name;
	uint32_t address;
	uint16_t read_trap;
	uint16_t written;
};

#define ODD_KERNELS(memory) { odd_add_ ## memory, odd_cmpi_ ## memory, odd_scxt_ ## memory, odd_movbz_ ## memory, \
	odd_movbs_ ## memory }
#define DECLARE_ODD_KERNELS(memory) \
	uint16_t odd_add_ ## memory(uint16_t operand); \
	uint16_t odd_cmpi_ ## memory(void); \
	uint16_t odd_scxt_ ## memory(void); \
	uint16_t odd_movbz_ ## memory(void); \
	uint16_t odd_movbs_ ## memory(void)
DECLARE_ODD_KERNELS(external_ram);
DECLARE_ODD_KERNELS(sram);
DECLARE_ODD_KERNELS(internal_ram);
DECLARE_ODD_KERNELS(xbus_ram);
DECLARE_ODD_KERNELS(mdl);
DECLARE_ODD_KERNELS(xadrs4);

#define DECLARE_RMW(name) \
	uint16_t rmw_addb_ ## name(void); \
	uint16_t rmw_orb_ ## name(void); \
	uint16_t rmw_xorb_ ## name(void)
DECLARE_RMW(mdl_low);
DECLARE_RMW(mdl_high);
DECLARE_RMW(capture_low);
DECLARE_RMW(capture_high);
DECLARE_RMW(xadrs4_low);
DECLARE_RMW(xadrs4_high);

uint16_t copy_word(uint16_t from, uint16_t to, uint16_t page);
void handle_copy_trap(void);

struct odd_kernels {
	uint16_t (*add)(uint16_t operand);
	uint16_t (*cmpi)(void);
	uint16_t (*scxt)(void);
	uint16_t (*movbz)(void);
	uint16_t (*movbs)(void);
};

struct odd_instruction_case {
	const char *name;
	uint32_t address;
	bool is_external;
	uint16_t read_trap;
	// The word 1234 at a direct odd address. The external bus leaves an undefined low byte.
	uint16_t read_word;
	struct odd_kernels kernels;
};

struct rmw_case {
	const char *name;
	uint16_t address;
	uint16_t (*low[3])(void);
	uint16_t (*high[3])(void);
};

struct copy_case {
	const char *name;
	uint32_t from;
	uint32_t to;
	uint16_t trap;
	uint16_t written;
};

static volatile uint16_t __huge external_ram;
static volatile uint16_t trap_flags;

uint16_t mdl_movb_register(uint8_t operand);
uint16_t mdl_movb_immediate(void);
uint16_t mdl_orb_immediate(void);
uint16_t read_odd_timer(void);
uint16_t read_odd_internal_ram(void);

static const struct access_case ACCESS_CASES[] = {
	{ "external RAM", (uint32_t) &external_ram, 0x1256, 0x5634 },
	{ "internal RAM", INTERNAL_RAM, 0x1256, 0x5634 },
	{ "SFR MDL", (uint16_t) &CORE_MDL, 0x0056, 0x5600 },
	{ "SFR T2", (uint16_t) &GPT_T2, 0x0056, 0x5600 },
	{ "SFR CAPREL", (uint16_t) &GPT_CAPREL, 0x0056, 0x5600 },
	{ "ESFR XADRS4", (uint16_t) &XBUS_XADRS1_3, 0x0056, 0x5600 },
	{ "X-Bus RAM", XBUS_RAM, 0x5656, 0x5656 },
};

// The external bus transfers only the high byte of the word, the memory on the chip takes the whole word.
static const struct odd_word_case ODD_WORD_CASES[] = {
	{ "Odd words in the external RAM", EXTERNAL_RAM, CORE_TFR_ILLOPA, 0x5634 },
	{ "Odd words in the on-chip SRAM", SRAM, CORE_TFR_ILLOPA, 0x5678 },
	{ "Odd words in the internal RAM", INTERNAL_RAM, CORE_TFR_ILLOPA, 0x5678 },
	{ "Odd words in the X-Bus RAM", XBUS_RAM, CORE_TFR_ILLOPA, 0x5678 },
	{ "Odd words in the SFR MDL", (uint16_t) &CORE_MDL, 0, 0x5678 },
	{ "Odd words in the SFR T2", (uint16_t) &GPT_T2, 0, 0x5678 },
	{ "Odd words in the ESFR XADRS4", (uint16_t) &XBUS_XADRS1_3, 0, 0x5678 },
};

static const struct odd_instruction_case ODD_INSTRUCTION_CASES[] = {
	{ "external RAM", EXTERNAL_RAM, true, CORE_TFR_ILLOPA, 0, ODD_KERNELS(external_ram) },
	{ "on-chip SRAM", SRAM, false, CORE_TFR_ILLOPA, 0x1234, ODD_KERNELS(sram) },
	{ "internal RAM", INTERNAL_RAM, false, CORE_TFR_ILLOPA, 0x1234, ODD_KERNELS(internal_ram) },
	{ "X-Bus RAM", XBUS_RAM, false, CORE_TFR_ILLOPA, 0x1200, ODD_KERNELS(xbus_ram) },
	{ "SFR MDL", (uint16_t) &CORE_MDL, false, 0, 0x1234, ODD_KERNELS(mdl) },
	{ "ESFR XADRS4", (uint16_t) &XBUS_XADRS1_3, false, 0, 0x1234, ODD_KERNELS(xadrs4) },
};

#define RMW_KERNELS(name) { rmw_addb_ ## name, rmw_orb_ ## name, rmw_xorb_ ## name }
static const struct rmw_case RMW_CASES[] = {
	{ "SFR MDL", (uint16_t) &CORE_MDL, RMW_KERNELS(mdl_low), RMW_KERNELS(mdl_high) },
	{ "SFR CAPREL", (uint16_t) &GPT_CAPREL, RMW_KERNELS(capture_low), RMW_KERNELS(capture_high) },
	{ "ESFR XADRS4", (uint16_t) &XBUS_XADRS1_3, RMW_KERNELS(xadrs4_low), RMW_KERNELS(xadrs4_high) },
};

// ADDB, ORB and XORB of 56 with the word 1234. The other byte becomes 0.
static const uint16_t RMW_LOW_WORDS[] = { 0x008A, 0x0076, 0x0062 };
static const uint16_t RMW_HIGH_WORDS[] = { 0x6800, 0x5600, 0x4400 };
static const uint16_t RMW_LOW_FLAGS[] = { CORE_PSW_N | CORE_PSW_V, 0, 0 };

static const struct copy_case COPY_CASES[] = {
	{ "odd external RAM to the internal RAM", EXTERNAL_RAM + 1, INTERNAL_RAM, CORE_TFR_ILLOPA, 0x0012 },
	{ "odd on-chip SRAM to the internal RAM", SRAM + 1, INTERNAL_RAM, CORE_TFR_ILLOPA, 0x0012 },
	{ "odd internal RAM to the external RAM", INTERNAL_RAM + 1, EXTERNAL_RAM, CORE_TFR_ILLOPA, 0x0012 },
	{ "odd SFR to the internal RAM", (uint16_t) &CORE_MDL + 1, INTERNAL_RAM, 0, 0x0012 },
	{ "internal RAM to the odd external RAM", INTERNAL_RAM, EXTERNAL_RAM + 1, CORE_TFR_ILLOPA, 0x1278 },
	{ "internal RAM to the odd on-chip SRAM", INTERNAL_RAM, SRAM + 1, CORE_TFR_ILLOPA, 0x1234 },
	{ "external RAM to the odd internal RAM", EXTERNAL_RAM, INTERNAL_RAM + 1, CORE_TFR_ILLOPA, 0x1234 },
	{ "internal RAM to an odd SFR", INTERNAL_RAM, (uint16_t) &CORE_MDL + 1, CORE_TFR_ILLOPA, 0x1234 },
	{ "odd SFR to an odd SFR", (uint16_t) &CORE_MDL + 1, (uint16_t) &GPT_CAPREL + 1, CORE_TFR_ILLOPA, 0x0012 },
};

__attribute__((interrupt(TRAP_CLASS_B))) static void handle_class_b(void) {
	trap_flags = CORE_TFR;
	CORE_TFR = 0;
}

static void test_width(const struct access_case *access) {
	uint32_t address = access->address;
	uint16_t saved = WORD(address);
	WORD(address) = 0x1234;
	uint8_t low = BYTE(address);
	uint8_t high = BYTE(address + 1);
	BYTE(address) = 0x56;
	uint16_t after_low_byte = WORD(address);
	WORD(address) = 0x1234;
	BYTE(address + 1) = 0x56;
	uint16_t after_high_byte = WORD(address);
	WORD(address) = saved;

	test_category(access->name);
	test_eq_u32("byte reads", 0x1234, (high << 8) | low);
	test_eq_u32("word after a write of the low byte", access->after_low_byte, after_low_byte);
	test_eq_u32("word after a write of the high byte", access->after_high_byte, after_high_byte);
}

static void test_odd_words(void) {
	irq_set_handler(TRAP_CLASS_B, handle_class_b);
	for (unsigned int index = 0; index < ARRAY_SIZE(ODD_WORD_CASES); index++) {
		const struct odd_word_case *memory = &ODD_WORD_CASES[index];
		uint32_t address = memory->address;
		uint16_t saved = WORD(address);
		WORD(address) = 0x1234;
		trap_flags = 0;
		uint16_t read = WORD(address + 1);
		test_settle();
		uint16_t read_flags = trap_flags;
		trap_flags = 0;
		WORD(address + 1) = 0x5678;
		test_settle();
		uint16_t written = WORD(address);
		WORD(address) = saved;

		test_category(memory->name);
		test_eq_u32("trap of an odd word read", memory->read_trap, read_flags);
		test_eq_u32("an odd word read returns the high byte", 0x0012, read);
		test_eq_u32("trap of an odd word write", CORE_TFR_ILLOPA, trap_flags);
		test_eq_u32("word after an odd word write", memory->written, written);
	}

	GPT_T2 = 0x1234;
	uint16_t timer = read_odd_timer();
	uint16_t saved = WORD((uint32_t) INTERNAL_RAM);
	WORD((uint32_t) INTERNAL_RAM) = 0x1234;
	uint16_t internal_ram = read_odd_internal_ram();
	WORD((uint32_t) INTERNAL_RAM) = saved;
	test_install_trap_handlers();
	test_category("Odd word read with a direct address");
	test_eq_u32("an SFR returns the whole word", 0x1234, timer);
	test_eq_u32("the internal RAM returns the whole word", 0x1234, internal_ram);
}

// Returns the word after the instruction. The result of the kernel goes to RESULT.
static uint16_t run_on_word(uint32_t address, uint16_t (*kernel)(void), uint16_t *result) {
	uint16_t saved = WORD(address);
	WORD(address) = 0x1234;
	trap_flags = 0;
	*result = kernel();
	test_settle();
	uint16_t written = WORD(address);
	WORD(address) = saved;
	return written;
}

static uint16_t add_to_word(uint32_t address, uint16_t (*kernel)(uint16_t operand), uint16_t operand) {
	uint16_t saved = WORD(address);
	WORD(address) = 0x1234;
	trap_flags = 0;
	kernel(operand);
	test_settle();
	uint16_t written = WORD(address);
	WORD(address) = saved;
	return written;
}

static void test_odd_instructions(void) {
	irq_set_handler(TRAP_CLASS_B, handle_class_b);
	for (unsigned int index = 0; index < ARRAY_SIZE(ODD_INSTRUCTION_CASES); index++) {
		const struct odd_instruction_case *memory = &ODD_INSTRUCTION_CASES[index];
		const struct odd_kernels *kernels = &memory->kernels;
		uint16_t result;
		test_category("Instructions with an odd word");
		printf("# %s\n", memory->name);
		// The operand must not give a carry from an undefined low byte.
		uint16_t written = add_to_word(memory->address, kernels->add, memory->is_external ? 0x5600 : 0x5678);
		test_eq_u32("ADD mem, Rn: the trap", CORE_TFR_ILLOPA, trap_flags);
		test_eq_u32("ADD mem, Rn: the word", memory->is_external ? 0x6834 : memory->read_word + 0x5678, written);
		run_on_word(memory->address, kernels->cmpi, &result);
		test_eq_u32("CMPI1 Rn, mem: the trap", memory->read_trap, trap_flags);
		if (!memory->is_external)
			test_eq_u32("CMPI1 Rn, mem compares the word", memory->read_word == 0x1234 ? CORE_PSW_Z : 0, result);
		run_on_word(memory->address, kernels->scxt, &result);
		test_eq_u32("SCXT Rn, mem: the trap", memory->read_trap, trap_flags);
		if (!memory->is_external)
			test_eq_u32("SCXT Rn, mem loads the word", memory->read_word, result);
		written = run_on_word(memory->address, kernels->movbz, &result);
		test_eq_u32("MOVBZ mem, Rb: the trap", 0, trap_flags);
		test_eq_u32("MOVBZ mem, Rb: the word", memory->is_external ? 0x0034 : 0x0080, written);
		written = run_on_word(memory->address, kernels->movbs, &result);
		test_eq_u32("MOVBS mem, Rb: the trap", 0, trap_flags);
		test_eq_u32("MOVBS mem, Rb: the word", memory->is_external ? 0xFF34 : 0xFF80, written);
	}
	test_install_trap_handlers();
}

static void test_byte_operations(void) {
	static const char *const NAMES[] = { "ADDB", "ORB", "XORB" };
	for (unsigned int index = 0; index < ARRAY_SIZE(RMW_CASES); index++) {
		const struct rmw_case *target = &RMW_CASES[index];
		test_category("Byte operations on the address of a register");
		printf("# %s\n", target->name);
		for (unsigned int operation = 0; operation < ARRAY_SIZE(NAMES); operation++) {
			uint16_t low_flags;
			uint16_t high_flags;
			uint16_t low = run_on_word(target->address, target->low[operation], &low_flags);
			uint16_t high = run_on_word(target->address, target->high[operation], &high_flags);
			printf("# %s mem, Rb\n", NAMES[operation]);
			test_eq_u32("the low byte changes, the high byte becomes 0", RMW_LOW_WORDS[operation], low);
			test_eq_u32("the flags of the low byte", RMW_LOW_FLAGS[operation], low_flags);
			test_eq_u32("the high byte changes, the low byte becomes 0", RMW_HIGH_WORDS[operation], high);
			test_eq_u32("the flags of the high byte", 0, high_flags);
		}
	}
}

// DPP2 selects the first page of a segment, DPP3 the registers and the internal RAM.
static uint16_t copy_pointer(uint32_t address) {
	return address < 0x10000 ? address : 0x8000 | (address & 0x3FFF);
}

static uint16_t copy_page(uint32_t from, uint32_t to) {
	return (from < 0x10000 ? to : from) >> 14;
}

static void test_odd_copies(void) {
	irq_set_handler(TRAP_CLASS_B, handle_copy_trap);
	for (unsigned int index = 0; index < ARRAY_SIZE(COPY_CASES); index++) {
		const struct copy_case *copy = &COPY_CASES[index];
		uint32_t source = copy->from & ~1UL;
		uint32_t destination = copy->to & ~1UL;
		uint16_t saved_source = WORD(source);
		uint16_t saved_destination = WORD(destination);
		WORD(destination) = 0x5678;
		WORD(source) = 0x1234;
		WORD((uint32_t) COPY_FLAGS) = 0;
		uint16_t from = copy_pointer(copy->from);
		uint16_t next = copy_word(from, copy_pointer(copy->to), copy_page(copy->from, copy->to));
		uint16_t written = WORD(destination);
		WORD(destination) = saved_destination;
		WORD(source) = saved_source;

		test_category("MOV [Rn], [Rm+] with an odd address");
		printf("# %s\n", copy->name);
		test_eq_u32("the trap", copy->trap, WORD((uint32_t) COPY_FLAGS));
		test_eq_u32("the word", copy->written, written);
		test_eq_u32("the source pointer moves by 2", from + 2, next);
	}
	test_install_trap_handlers();
}

static void test_register_forms(void) {
	test_category("Byte instructions with a register address");
	test_eq_u32("MOVB mem, Rb clears the high byte", 0x0056, mdl_movb_register(0x56));
	test_eq_u32("MOVB reg, #data8 clears the high byte", 0x0056, mdl_movb_immediate());
	test_eq_u32("ORB reg, #data8 clears the high byte", 0x0037, mdl_orb_immediate());
}

static void test_xbus_ram_size(void) {
	test_category("Size of the X-Bus RAM");
	XBUS_XADRS1_2 = LARGE_WINDOW_SELECT;
	for (uint16_t offset = 0; offset < XBUS_RAM_SIZE; offset += 2)
		WORD(LARGE_WINDOW + offset) = offset;
	uint16_t wrong = 0;
	for (uint16_t repeat = 0; repeat < LARGE_WINDOW_REPEATS; repeat++) {
		for (uint16_t offset = 0; offset < XBUS_RAM_SIZE; offset += 2)
			wrong += WORD(LARGE_WINDOW + repeat * XBUS_RAM_SIZE + offset) != offset;
	}
	XBUS_XADRS1_2 = XBUS_RAM_WINDOW;
	test_eq_u32("1 KB repeats in a window of 16 KB", 0, wrong);
}

int main(void) {
	test_start("Access width");
	GPT_T2CON = 0;
	uint16_t saved_address = XBUS_XADRS1_2;
	uint16_t saved_control = XBUS_XBCON1_2;
	XBUS_XADRS1_2 = XBUS_RAM_WINDOW;
	XBUS_XBCON1_2 = XBUS_XBCON1_0;
	for (unsigned int index = 0; index < ARRAY_SIZE(ACCESS_CASES); index++)
		test_width(&ACCESS_CASES[index]);
	test_xbus_ram_size();
	test_register_forms();
	test_byte_operations();
	test_odd_words();
	test_odd_instructions();
	test_odd_copies();
	XBUS_XBCON1_2 = saved_control;
	XBUS_XADRS1_2 = saved_address;
	return test_finish();
}
