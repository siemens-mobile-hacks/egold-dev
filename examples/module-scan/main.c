#include <stdbool.h>
#include "printf.h"
#include "wdt.h"

#define XBUS_WINDOWS 6
#define EBU_WINDOWS 4
#define XBUS_CONTROL (XBUS_XBCON1__BUSACT | XBUS_XBCON1__BTYP_DEMUX_16BIT | XBUS_XBCON1__MCTC)
#define SFR_AREA_SIZE 0x200
#define SMALLEST_WINDOW 0x100
#define SCAN_ADDRESS 0x80000UL
#define SCAN_SIZE 0x2000
#define SCAN_WORD(offset) (*(volatile uint16_t __huge *) (SCAN_ADDRESS + (offset)))

struct module {
	uint8_t number;
	const char *name;
};

// The windows 1-4 select an address in the first megabyte, the windows 5-6 in the whole address space.
// The PMB7870 specification says so. The windows 5-6 are also tried with the format of the windows 1-4.
struct window_setup {
	unsigned int index;
	uint16_t address_select;
};

static const struct window_setup WINDOW_SETUPS[] = {
	{ 0, 0x8005 },
	{ 1, 0x8005 },
	{ 2, 0x8005 },
	{ 3, 0x8005 },
	{ 4, 0x0801 },
	{ 4, 0x8005 },
	{ 5, 0x0801 },
	{ 5, 0x8005 },
};

// The numbers come from the PMB7870 and PMB7880 specifications and from the registers of the PMB7850.
static const struct module MODULES[] = {
	{ 0x21, "TPU" },
	{ 0x23, "PCL" },
	{ 0x24, "MEAS" },
	{ 0x40, "SCCU or CGU" },
	{ 0x44, "ASC" },
	{ 0x45, "SSC" },
	{ 0x46, "I2C" },
	{ 0x49, "RTC" },
	{ 0x50, "CAPCOM" },
	{ 0x58, "GPT" },
	{ 0x61, "SCU" },
	{ 0xA1, "LPSA" },
	{ 0xA3, "I2C" },
	{ 0xA4, "GEA" },
	{ 0xA7, "AFC" },
	{ 0xA8, "KEYPAD" },
	{ 0xA9, "XBIU" },
	{ 0xAA, "MCS" },
	{ 0xAB, "SIM" },
	{ 0xAC, "SCCU" },
	{ 0xAE, "CGU" },
	{ 0xAF, "TPU" },
};

static const char *get_module_name(uint8_t number) {
	for (unsigned int index = 0; index < ARRAY_SIZE(MODULES); index++) {
		if (MODULES[index].number == number)
			return MODULES[index].name;
	}
	return "???";
}

static bool is_module_id(uint16_t value) {
	uint8_t number = value >> 8;
	return (number >= 0x21 && number <= 0x24) || (number >= 0x40 && number <= 0x61) || (number >= 0xA0 && number <= 0xBF);
}

static void print_module(uint16_t address, uint16_t id) {
	printf("%04X: ID=%04X; MOD_NUM=%02X; MOD_REV=%02X [%s]\n", address, id, id >> 8, id & 0xFF, get_module_name(id >> 8));
}

static void print_bus_registers(void) {
	printf("SYSCON=%04X BUSCON0=%04X\n", CORE_SYSCON, EBU_BUSCON0);
	for (unsigned int index = 0; index < EBU_WINDOWS; index++)
		printf("ADDRSEL%u=%04X BUSCON%u=%04X\n", index + 1, EBU_ADDRSEL1_(index), index + 1, EBU_BUSCON1_(index));
	for (unsigned int index = 0; index < XBUS_WINDOWS; index++)
		printf("XADRS%u=%04X XBCON%u=%04X\n", index + 1, XBUS_XADRS1_(index), index + 1, XBUS_XBCON1_(index));
}

static void print_writable_bits(const char *name, unsigned int number, volatile uint16_t __sfr *reg) {
	uint16_t saved = *reg;
	*reg = 0xFFFF;
	uint16_t ones = *reg;
	*reg = 0;
	uint16_t zeros = *reg;
	*reg = saved;
	printf("%s%u: writable bits %04X\n", name, number, ones & ~zeros);
}

// An active window may hold the memory in use, so only the inactive windows are changed.
static void scan_address_registers(void) {
	for (unsigned int index = 0; index < EBU_WINDOWS; index++) {
		if (!(EBU_BUSCON1_(index) & EBU_BUSCON1__BUSACT))
			print_writable_bits("ADDRSEL", index + 1, &EBU_ADDRSEL1_(index));
	}
	for (unsigned int index = 0; index < XBUS_WINDOWS; index++) {
		if (!(XBUS_XBCON1_(index) & XBUS_XBCON1__BUSACT))
			print_writable_bits("XADRS", index + 1, &XBUS_XADRS1_(index));
	}
}

static void scan_sfr_area(uint16_t start) {
	for (uint16_t offset = 0; offset < SFR_AREA_SIZE; offset += 2) {
		uint16_t address = start + offset;
		if (address == (uint16_t) &ASC0_RXB || address == (uint16_t) &ASC1_RXB)
			continue;
		uint16_t value = MMIO16(address);
		if (is_module_id(value) && MMIO16(address) == value)
			print_module(address, value);
	}
}

static uint16_t clear_highest_bit(uint16_t value) {
	uint16_t bit = 0x8000;
	while (!(value & bit))
		bit >>= 1;
	return value & ~bit;
}

static bool is_mirror(uint16_t offset) {
	return offset >= SMALLEST_WINDOW && SCAN_WORD(offset) == SCAN_WORD(clear_highest_bit(offset));
}

static bool is_writable(uint16_t offset) {
	uint16_t value = SCAN_WORD(offset);
	SCAN_WORD(offset) = ~value;
	bool has_changed = SCAN_WORD(offset) != value;
	SCAN_WORD(offset) = value;
	return has_changed;
}

static void print_mirrors(void) {
	for (uint16_t period = SMALLEST_WINDOW; period < SCAN_SIZE; period <<= 1) {
		uint16_t differences = 0;
		for (uint16_t offset = 0; offset < SCAN_SIZE - period; offset += 2) {
			if (SCAN_WORD(offset) != SCAN_WORD(offset + period))
				differences++;
		}
		wdt_serve();
		printf("  repeats after %04X: %u different words\n", period, differences);
	}
}

static void scan_window(const struct window_setup *setup) {
	uint16_t saved_address = XBUS_XADRS1_(setup->index);
	uint16_t saved_control = XBUS_XBCON1_(setup->index);

	printf("Window %u, XADRS=%04X\n", setup->index + 1, setup->address_select);
	for (uint16_t offset = 0; offset < SCAN_SIZE; offset += 2)
		SCAN_WORD(offset) = offset;
	wdt_serve();

	XBUS_XBCON1_(setup->index) = 0;
	XBUS_XADRS1_(setup->index) = setup->address_select;
	XBUS_XBCON1_(setup->index) = XBUS_CONTROL;
	uint16_t covered = 0;
	uint16_t empty = 0;
	for (uint16_t offset = 0; offset < SCAN_SIZE; offset += 2) {
		uint16_t value = SCAN_WORD(offset);
		if (value != offset)
			covered++;
		if (value == 0xFFFF)
			empty++;
	}
	wdt_serve();
	printf("  covers %u of %u words, %u words are FFFF\n", covered, SCAN_SIZE / 2, empty);

	if (covered) {
		print_mirrors();
		uint16_t writable = 0;
		for (uint16_t offset = 0; offset < SCAN_SIZE; offset += 2) {
			uint16_t value = SCAN_WORD(offset);
			if (!is_module_id(value) || SCAN_WORD(offset) != value || is_mirror(offset))
				continue;
			if (is_writable(offset)) {
				writable++;
				continue;
			}
			printf("  +");
			print_module(offset, value);
			wdt_serve();
		}
		printf("  %u writable words look like an ID\n", writable);
	}

	XBUS_XBCON1_(setup->index) = 0;
	XBUS_XADRS1_(setup->index) = saved_address;
	XBUS_XBCON1_(setup->index) = saved_control;
}

int main(void) {
	wdt_init();

	printf("Bus registers\n");
	print_bus_registers();
	scan_address_registers();
	wdt_serve();

	printf("ESFR area\n");
	scan_sfr_area(0xF000);
	printf("SFR area\n");
	scan_sfr_area(0xFE00);
	wdt_serve();

	for (unsigned int index = 0; index < ARRAY_SIZE(WINDOW_SETUPS); index++)
		scan_window(&WINDOW_SETUPS[index]);

	printf("Done.\n");
	return 0;
}
