#include "access.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define BYTE(address) (*(volatile uint8_t __huge *) (address))
#define WORD(address) (*(volatile uint16_t __huge *) (address))
#define XBUS_RAM 0xE800
#define XBUS_RAM_WINDOW 0x0E82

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

// The external bus transfers one byte, the memory on the chip takes the whole word.
static const struct odd_word_case ODD_WORD_CASES[] = {
	{ "Odd words in the external RAM", 0x60000, CORE_TFR_ILLOPA, 0x5634 },
	{ "Odd words in the on-chip SRAM", 0x40000, CORE_TFR_ILLOPA, 0x5678 },
	{ "Odd words in the internal RAM", INTERNAL_RAM, CORE_TFR_ILLOPA, 0x5678 },
	{ "Odd words in the SFR MDL", (uint16_t) &CORE_MDL, 0, 0x5678 },
	{ "Odd words in the SFR T2", (uint16_t) &GPT_T2, 0, 0x5678 },
	{ "Odd words in the ESFR XADRS4", (uint16_t) &XBUS_XADRS1_3, 0, 0x5678 },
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

static void test_register_forms(void) {
	test_category("Byte instructions with a register address");
	test_eq_u32("MOVB mem, Rb clears the high byte", 0x0056, mdl_movb_register(0x56));
	test_eq_u32("MOVB reg, #data8 clears the high byte", 0x0056, mdl_movb_immediate());
	test_eq_u32("ORB reg, #data8 clears the high byte", 0x0037, mdl_orb_immediate());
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
	XBUS_XBCON1_2 = saved_control;
	XBUS_XADRS1_2 = saved_address;
	test_register_forms();
	test_odd_words();
	return test_finish();
}
