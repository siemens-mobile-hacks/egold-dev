#include "amd.h"
#include "printf.h"

#define INTEL_READ_ARRAY 0xFF
#define NOT_A_COMMAND 0x00
#define WRONG_UNLOCK_1_ADDRESS 0x554

static const uint16_t AUTOSELECT_WORDS[] = {
	0x0001, 0x227E, 0x0000, 0x0098, 0x0001, 0x0000, 0x0000, 0x0000,
	0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x0000, 0x2212, 0x2200,
};

static uint16_t array[AMD_SAMPLE_WORDS];

static bool is_array_visible(void) {
	return amd_has_words(FLASH_BASE, array, AMD_SAMPLE_WORDS);
}

static bool is_id_visible(const struct amd_flash *flash) {
	return FLASH_WORD(FLASH_BASE) == flash->manufacturer && FLASH_WORD(FLASH_BASE + 2) == flash->device[0];
}

static void test_modes(const struct amd_flash *flash) {
	test_category("Query and autoselect");
	amd_enter_query();
	test_check("the CFI query is visible", amd_is_query_visible());
	amd_reset();
	test_check("a reset leaves the CFI query", is_array_visible());

	amd_send_command(AMD_CMD_AUTOSELECT);
	test_check("the ID is visible", is_id_visible(flash));
	uint16_t protection = FLASH_WORD(FLASH_BASE + AMD_AUTOSELECT_PROTECTION * 2);
	uint16_t indicator = FLASH_WORD(FLASH_BASE + AMD_AUTOSELECT_INDICATOR * 2);
	printf("# sector protection %04X, indicator %04X\n", protection, indicator);
	amd_enter_query();
	test_check("autoselect accepts the CFI query", amd_is_query_visible());
	amd_reset();
	test_check("one reset leaves the query of autoselect", is_array_visible());
}

static void test_autoselect_words(void) {
	static const uint16_t IGNORED_ADDRESS_LINES[] = { 0, BIT(4), BIT(5), BIT(7) };

	test_category("Autoselect words");
	amd_send_command(AMD_CMD_AUTOSELECT);
	for (uint16_t i = 0; i < ARRAY_SIZE(IGNORED_ADDRESS_LINES); i++) {
		uint32_t address = FLASH_BASE + IGNORED_ADDRESS_LINES[i] * 2;
		printf("# address %08lX\n", address);
		test_check("the 16 words are visible", amd_has_words(address, AUTOSELECT_WORDS, ARRAY_SIZE(AUTOSELECT_WORDS)));
	}
	amd_reset();
}

static void test_ignored_commands(void) {
	test_category("Ignored commands");
	FLASH_WORD(FLASH_BASE) = AMD_CMD_AUTOSELECT;
	test_check("autoselect needs the unlock cycles", is_array_visible());
	amd_reset();

	FLASH_WORD(FLASH_BASE + WRONG_UNLOCK_1_ADDRESS * 2) = AMD_CMD_UNLOCK_1;
	FLASH_WORD(FLASH_BASE + AMD_UNLOCK_2_ADDRESS * 2) = AMD_CMD_UNLOCK_2;
	FLASH_WORD(FLASH_BASE + AMD_UNLOCK_1_ADDRESS * 2) = AMD_CMD_AUTOSELECT;
	test_check("an unlock at a wrong address is ignored", is_array_visible());
	amd_reset();

	amd_unlock();
	amd_reset();
	FLASH_WORD(FLASH_BASE + AMD_UNLOCK_1_ADDRESS * 2) = AMD_CMD_AUTOSELECT;
	test_check("a reset cancels the unlock cycles", is_array_visible());
	amd_reset();
}

// The datasheet asks for a reset, but any write leaves both modes.
static void test_exits(void) {
	static const uint16_t WRITES[] = { INTEL_READ_ARRAY, NOT_A_COMMAND };

	test_category("Exit by any write");
	for (uint16_t i = 0; i < ARRAY_SIZE(WRITES); i++) {
		printf("# write %04X\n", WRITES[i]);
		amd_enter_query();
		FLASH_WORD(FLASH_BASE) = WRITES[i];
		test_check("the write leaves the CFI query", is_array_visible());
		amd_reset();

		amd_send_command(AMD_CMD_AUTOSELECT);
		FLASH_WORD(FLASH_BASE) = WRITES[i];
		test_check("the write leaves autoselect", is_array_visible());
		amd_reset();
	}
}

static void test_secsi(const struct amd_flash *flash) {
	test_category("SecSi sector");
	amd_send_command(AMD_CMD_ENTER_SECSI);
	bool is_secsi_visible = !is_array_visible();
	uint16_t secsi[AMD_SAMPLE_WORDS];
	amd_read_words(FLASH_BASE, secsi, AMD_SAMPLE_WORDS);
	bool is_in_next_sector = amd_has_words(FLASH_BASE + flash->sector_size, secsi, AMD_SAMPLE_WORDS);
	bool is_in_last_sector = amd_has_words(FLASH_END - flash->sector_size, secsi, AMD_SAMPLE_WORDS);
	amd_reset();
	bool is_kept = !is_array_visible();
	amd_send_command(AMD_CMD_EXIT);
	FLASH_WORD(FLASH_BASE) = AMD_CMD_EXIT_CONFIRM;
	test_check("the next sector shows the SecSi sector too", is_in_next_sector);
	test_check("the last sector shows the SecSi sector too", is_in_last_sector);
	if (is_secsi_visible) {
		test_check("a reset does not leave the SecSi sector", is_kept);
	} else {
		test_skip("a reset in the SecSi sector", "the SecSi sector and the array have the same data");
	}
	test_check("the exit command returns to the array", is_array_visible());
}

int main(void) {
	struct amd_flash flash;
	test_start("AMD flash");
	if (!amd_open(&flash))
		return test_finish();
	amd_read_words(FLASH_BASE, array, AMD_SAMPLE_WORDS);
	if (!test_check("the array differs from the ID", !is_id_visible(&flash)))
		return test_finish();

	test_modes(&flash);
	test_autoselect_words();
	test_ignored_commands();
	test_exits();
	test_secsi(&flash);
	return test_finish();
}
