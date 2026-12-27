#include "irq.h"
#include "printf.h"
#include "test.h"

#define BYTE(address) (*(volatile uint8_t __huge *) (address))
#define WORD(address) (*(volatile uint16_t __huge *) (address))
#define INTERNAL_RAM 0xFB40
#define XBUS_RAM 0xE800
#define XBUS_RAM_WINDOW 0x0E82

struct access_case {
	const char *name;
	uint32_t address;
	uint16_t after_low_byte;
	uint16_t after_high_byte;
};

static volatile uint16_t __huge external_ram;
static volatile uint16_t trap_flags;

uint16_t mdl_movb_register(uint8_t operand);
uint16_t mdl_movb_immediate(void);
uint16_t mdl_orb_immediate(void);

static const struct access_case ACCESS_CASES[] = {
	{ "external RAM", (uint32_t) &external_ram, 0x1256, 0x5634 },
	{ "internal RAM", INTERNAL_RAM, 0x1256, 0x5634 },
	{ "SFR MDL", (uint16_t) &CORE_MDL, 0x0056, 0x5600 },
	{ "SFR T2", (uint16_t) &GPT_T2, 0x0056, 0x5600 },
	{ "SFR CAPREL", (uint16_t) &GPT_CAPREL, 0x0056, 0x5600 },
	{ "ESFR XADRS4", (uint16_t) &XBUS_XADRS1_3, 0x0056, 0x5600 },
	{ "X-Bus RAM", XBUS_RAM, 0x5656, 0x5656 },
};

static volatile uint16_t __sfr *const ODD_WORD_REGISTERS[] = { &CORE_MDL, &GPT_T2, &GPT_CAPREL };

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
	test_category("Word access to an odd SFR address");
	irq_set_handler(TRAP_CLASS_B, handle_class_b);
	for (unsigned int index = 0; index < ARRAY_SIZE(ODD_WORD_REGISTERS); index++) {
		uint32_t address = (uint16_t) ODD_WORD_REGISTERS[index];
		WORD(address) = 0x1234;
		trap_flags = 0;
		uint16_t read = WORD(address + 1);
		test_settle();
		uint16_t read_flags = trap_flags;
		trap_flags = 0;
		WORD(address + 1) = 0x5678;
		test_settle();
		uint16_t written = WORD(address);
		printf("# SFR %04lX\n", address);
		test_eq_u32("the read does not call a trap", 0, read_flags);
		test_eq_u32("the read returns the high byte", 0x0012, read);
		test_eq_u32("the write calls the class B trap", CORE_TFR_ILLOPA, trap_flags);
		test_eq_u32("the whole word is written", 0x5678, written);
	}
	test_install_trap_handlers();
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
