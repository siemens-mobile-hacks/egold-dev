#include <stdbool.h>
#include "printf.h"
#include "wdt.h"

#define CHIP_SELECTS 5
#define ADDRESS_SPACE_SIZE 0x1000000UL
// The windows 1-4 lie over the chip select 0. The RAM of this program is in one of them, at the address 0.
#define CS0_ADDRESS 0x200000UL
#define WINDOW_ADDRESS 0x800000UL
#define WINDOW_SIZE_8M 11
#define WINDOW_SELECT ((uint16_t) (WINDOW_ADDRESS >> 12 << EBU_ADDRSEL1__RGSAD_SHIFT) | WINDOW_SIZE_8M)
#define BUS_CONTROL (EBU_BUSCON0_BUSACT | EBU_BUSCON0_BTYP_DEMUX_16BIT)

#define DUMP_WORDS 0x180
#define DUMP_LINE_WORDS 32
#define CFI_START 0x10
#define INTEL_CFI_END 0x80
#define SECSI_WORDS 0x80
// Newer chips decode only the low bits: 555 and 2AA.
#define AMD_UNLOCK_1 0x5555
#define AMD_UNLOCK_2 0x2AAA

enum flash_command {
	FLASH_INTEL_READ_ID = 0x90,
	FLASH_AMD_ENTER_SECSI = 0x88,
	FLASH_AMD_READ_ID = 0x90,
	FLASH_AMD_EXIT_SECSI = 0x90,
	FLASH_CFI_QUERY = 0x98,
	FLASH_AMD_RESET = 0xF0,
	FLASH_INTEL_READ_ARRAY = 0xFF,
};

enum cfi_offset {
	CFI_QUERY_STRING = 0x10,
	CFI_COMMAND_SET = 0x13,
	CFI_PRI_ADDRESS = 0x15,
	CFI_DEVICE_SIZE = 0x27,
	CFI_ERASE_REGIONS = 0x2C,
	CFI_ERASE_REGION_1 = 0x2D,
};

enum cfi_command_set {
	CFI_INTEL_EXTENDED = 0x0001,
	CFI_AMD = 0x0002,
	CFI_INTEL_STANDARD = 0x0003,
	CFI_INTEL_PERFORMANCE = 0x0200,
};

typedef volatile uint16_t __huge *flash_t;

static uint16_t words[DUMP_WORDS];
static uint16_t secsi_words[SECSI_WORDS];

static uint16_t get_cfi_u16(uint16_t offset) {
	return (words[offset] & 0xFF) | (words[offset + 1] << 8);
}

static bool is_intel(void) {
	uint16_t set = get_cfi_u16(CFI_COMMAND_SET);
	return set == CFI_INTEL_EXTENDED || set == CFI_INTEL_STANDARD || set == CFI_INTEL_PERFORMANCE;
}

// An AMD chip ignores the second command, because the first one has already returned it to the array.
static void flash_reset(flash_t flash) {
	flash[0] = FLASH_AMD_RESET;
	flash[0] = FLASH_INTEL_READ_ARRAY;
}

static bool flash_has_query_string(flash_t flash) {
	return (flash[CFI_QUERY_STRING] & 0xFF) == 'Q' && (flash[CFI_QUERY_STRING + 1] & 0xFF) == 'R' &&
		(flash[CFI_QUERY_STRING + 2] & 0xFF) == 'Y';
}

static void flash_send_amd_command(flash_t flash, enum flash_command command) {
	flash[AMD_UNLOCK_1] = 0xAA;
	flash[AMD_UNLOCK_2] = 0x55;
	flash[AMD_UNLOCK_1] = command;
}

static void flash_read(flash_t flash, uint16_t start, uint16_t end) {
	for (uint16_t offset = start; offset < end; offset++)
		words[offset] = flash[offset];
}

static bool flash_read_cfi(flash_t flash) {
	flash_reset(flash);
	flash[0x55] = FLASH_CFI_QUERY;
	bool is_found = flash_has_query_string(flash);
	if (is_found)
		flash_read(flash, CFI_START, DUMP_WORDS);
	flash_reset(flash);
	return is_found;
}

static void flash_read_id(flash_t flash) {
	if (is_intel()) {
		flash[0] = FLASH_INTEL_READ_ID;
		flash_read(flash, 0, CFI_START);
		flash_read(flash, INTEL_CFI_END, DUMP_WORDS);
	} else {
		flash_send_amd_command(flash, FLASH_AMD_READ_ID);
		flash_read(flash, 0, CFI_START);
	}
	flash_reset(flash);
}

static void flash_read_secsi(flash_t flash) {
	flash_send_amd_command(flash, FLASH_AMD_ENTER_SECSI);
	for (uint16_t offset = 0; offset < SECSI_WORDS; offset++)
		secsi_words[offset] = flash[offset];
	flash_send_amd_command(flash, FLASH_AMD_EXIT_SECSI);
	flash[0] = 0;
}

// The same chip answers at both addresses when a higher address line is not connected or does not work yet.
static bool flash_is_mirror(flash_t flash, flash_t first) {
	flash[0x55] = FLASH_CFI_QUERY;
	bool is_mirror = flash_has_query_string(first);
	flash_reset(flash);
	return is_mirror;
}

static void print_dump(const uint16_t *data, uint16_t count) {
	for (uint16_t offset = 0; offset < count; offset++) {
		bool is_line_end = offset % DUMP_LINE_WORDS == DUMP_LINE_WORDS - 1;
		printf("%04X%c", data[offset], is_line_end ? '\n' : ' ');
		if (is_line_end)
			wdt_serve();
	}
}

static void print_pri(void) {
	uint16_t pri = get_cfi_u16(CFI_PRI_ADDRESS);
	if (pri > DUMP_WORDS - 5 || (words[pri] & 0xFF) != 'P') {
		printf("PRI: not found at %04X\n", pri);
		return;
	}
	printf("PRI: address %04X, version %c.%c\n", pri, words[pri + 3] & 0xFF, words[pri + 4] & 0xFF);
}

static void print_info(uint32_t size) {
	if (is_intel()) {
		printf("ID: %04X:%04X\n", words[0], words[1]);
	} else {
		printf("ID: %04X:%04X:%04X:%04X\n", words[0], words[1], words[0xE], words[0xF]);
	}
	printf("Command set: %04X\n", get_cfi_u16(CFI_COMMAND_SET));
	printf("Size: %06lX\n", size);
	for (uint16_t i = 0; i < (words[CFI_ERASE_REGIONS] & 0xFF); i++) {
		uint16_t region = CFI_ERASE_REGION_1 + i * 4;
		uint32_t blocks = (uint32_t) get_cfi_u16(region) + 1;
		uint32_t block_size = (uint32_t) get_cfi_u16(region + 2) << 8;
		printf("Erase region %u: %lu blocks of %06lX\n", i + 1, blocks, block_size);
	}
	print_pri();
}

static uint16_t scan_chip_select(uint16_t index, uint32_t start) {
	uint16_t count = 0;
	uint32_t address = start;
	while (address < ADDRESS_SPACE_SIZE) {
		flash_t flash = (flash_t) address;
		if (!flash_read_cfi(flash) || (count && flash_is_mirror(flash, (flash_t) start)))
			break;
		flash_read_id(flash);
		count++;

		uint32_t size = 1UL << (words[CFI_DEVICE_SIZE] & 0x1F);
		printf("\nCS%u, chip %u at %06lX\n", index, count, address);
		print_info(size);
		print_dump(words, DUMP_WORDS);
		if (get_cfi_u16(CFI_COMMAND_SET) == CFI_AMD) {
			flash_read_secsi(flash);
			printf("SecSi:\n");
			print_dump(secsi_words, SECSI_WORDS);
		}
		address += size;
	}
	return count;
}

static uint16_t scan_cs0(void) {
	uint16_t saved_control = EBU_BUSCON0;
	EBU_BUSCON0 = BUS_CONTROL;
	uint16_t count = scan_chip_select(0, CS0_ADDRESS);
	EBU_BUSCON0 = saved_control;
	return count;
}

static uint16_t scan_window(uint16_t window) {
	uint16_t saved_address = EBU_ADDRSEL1_(window);
	uint16_t saved_control = EBU_BUSCON1_(window);
	EBU_ADDRSEL1_(window) = WINDOW_SELECT;
	EBU_BUSCON1_(window) = BUS_CONTROL;
	uint16_t count = scan_chip_select(window + 1, WINDOW_ADDRESS);
	EBU_BUSCON1_(window) = saved_control;
	EBU_ADDRSEL1_(window) = saved_address;
	return count;
}

int main(void) {
	wdt_init();
	printf("CFI flash dump\n");

	uint16_t count = scan_cs0();
	for (uint16_t window = 0; window < CHIP_SELECTS - 1; window++) {
		if (EBU_BUSCON1_(window) & EBU_BUSCON1__BUSACT) {
			printf("\nCS%u is in use, skipped\n", window + 1);
		} else {
			count += scan_window(window);
		}
		wdt_serve();
	}

	printf("\nDone, %u chips found\n", count);
	return 0;
}
