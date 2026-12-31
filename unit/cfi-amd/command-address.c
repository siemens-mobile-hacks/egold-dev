#include "amd.h"
#include "printf.h"

#define ADDRESS_BITS 15
#define UNSPECIFIED_ADDRESS_BIT BIT(11)

enum command_cycle {
	CYCLE_UNLOCK_1,
	CYCLE_UNLOCK_2,
	CYCLE_COMMAND,
};

static struct amd_flash flash;

static bool is_id_visible(void) {
	return FLASH_WORD(FLASH_BASE) == flash.manufacturer && FLASH_WORD(FLASH_BASE + 2) == flash.device[0];
}

static void write_command(uint16_t offset, uint16_t command) {
	FLASH_WORD(FLASH_BASE + (uint32_t) offset * 2) = command;
}

static bool is_autoselect_accepted(enum command_cycle cycle, uint16_t changed_bits) {
	uint16_t offsets[] = { AMD_UNLOCK_1_ADDRESS, AMD_UNLOCK_2_ADDRESS, AMD_UNLOCK_1_ADDRESS };
	offsets[cycle] ^= changed_bits;
	write_command(offsets[CYCLE_UNLOCK_1], AMD_CMD_UNLOCK_1);
	write_command(offsets[CYCLE_UNLOCK_2], AMD_CMD_UNLOCK_2);
	write_command(offsets[CYCLE_COMMAND], AMD_CMD_AUTOSELECT);
	bool is_accepted = is_id_visible();
	amd_reset();
	return is_accepted;
}

static bool is_query_accepted(uint16_t offset) {
	write_command(offset, AMD_CMD_CFI_QUERY);
	bool is_accepted = amd_is_query_visible();
	amd_reset();
	return is_accepted;
}

static uint16_t find_compared_bits(enum command_cycle cycle) {
	uint16_t compared = 0;
	for (uint16_t bit = 0; bit < ADDRESS_BITS; bit++) {
		if (!is_autoselect_accepted(cycle, 1 << bit))
			compared |= 1 << bit;
	}
	return compared;
}

static uint16_t find_compared_query_bits(void) {
	uint16_t compared = 0;
	for (uint16_t bit = 0; bit < ADDRESS_BITS; bit++) {
		if (!is_query_accepted(AMD_QUERY_ADDRESS ^ (1 << bit)))
			compared |= 1 << bit;
	}
	return compared;
}

// The datasheet leaves only the bits above A11 as "don't care", but the chip ignores A11 too.
static void check_compared_bits(const char *name, enum command_cycle cycle) {
	uint16_t compared = find_compared_bits(cycle);
	printf("# compared bits %04X\n", compared);
	test_eq_u32(name, 0x07FF, compared & ~UNSPECIFIED_ADDRESS_BIT);
}

static void test_addresses(void) {
	test_category("Address of a command");
	test_check("the CFI query works at 55", is_query_accepted(AMD_QUERY_ADDRESS));
	test_eq_u32("compared bits of the CFI query", 0x00FF, find_compared_query_bits());
	check_compared_bits("compared bits of the first unlock cycle", CYCLE_UNLOCK_1);
	check_compared_bits("compared bits of the second unlock cycle", CYCLE_UNLOCK_2);
	check_compared_bits("compared bits of the command cycle", CYCLE_COMMAND);
}

static bool is_byte_autoselect_accepted(uint16_t second_byte) {
	FLASH_BYTE(FLASH_BASE + AMD_UNLOCK_1_ADDRESS * 2) = AMD_CMD_UNLOCK_1;
	FLASH_BYTE(FLASH_BASE + AMD_UNLOCK_2_ADDRESS * 2 + second_byte) = AMD_CMD_UNLOCK_2;
	FLASH_BYTE(FLASH_BASE + AMD_UNLOCK_1_ADDRESS * 2) = AMD_CMD_AUTOSELECT;
	return is_id_visible();
}

// The chip has no byte select pins and reads a command from D0-D7.
static void test_data_lines(void) {
	test_category("Data lines of a command");
	write_command(AMD_UNLOCK_1_ADDRESS, 0x1200 | AMD_CMD_UNLOCK_1);
	write_command(AMD_UNLOCK_2_ADDRESS, 0x3400 | AMD_CMD_UNLOCK_2);
	write_command(AMD_UNLOCK_1_ADDRESS, 0x5600 | AMD_CMD_AUTOSELECT);
	test_check("a command ignores D8-D15", is_id_visible());
	amd_reset();

	test_check("a command of even bytes is accepted", is_byte_autoselect_accepted(0));
	FLASH_BYTE(FLASH_BASE) = AMD_CMD_RESET;
	test_check("an even byte resets the chip", !is_id_visible());
	amd_reset();
	test_check("the byte of an odd address is on D0-D7 too", is_byte_autoselect_accepted(1));
	FLASH_BYTE(FLASH_BASE + 1) = AMD_CMD_RESET;
	test_check("an odd byte resets the chip", !is_id_visible());
	amd_reset();
}

int main(void) {
	test_start("AMD flash command address");
	if (!amd_open(&flash))
		return test_finish();
	if (!test_check("the array differs from the ID", !is_id_visible()))
		return test_finish();
	test_addresses();
	test_data_lines();
	return test_finish();
}
