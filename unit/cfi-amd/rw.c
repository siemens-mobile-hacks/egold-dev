#include "amd.h"
#include "printf.h"

#define TEST_WORD 0x5AA5
#define BUFFER_OFFSET 0x100
#define ABORT_OFFSET 0x200
#define PROGRAM_SUSPEND_OFFSET 0x1000
#define UNLOCK_BYPASS_OFFSET 0x2000

static struct amd_flash flash;
static uint32_t sector;
static uint32_t other_address;
static uint16_t other_data[AMD_SAMPLE_WORDS];

static bool is_other_sector_readable(void) {
	return amd_has_words(other_address, other_data, AMD_SAMPLE_WORDS);
}

static void test_word_program(void) {
	test_category("Word program");
	stopwatch_t start = amd_start_word_program(sector, TEST_WORD);
	uint16_t status = FLASH_WORD(sector);
	struct amd_operation program = amd_wait_program(&flash, sector, start);
	printf("# first status %04X, %lu toggles, %lu us\n", status, program.toggles, program.elapsed_us);
	test_eq_u32("a word program completes", AMD_RESULT_DONE, program.result);
	test_eq_u32("DQ7 is the inverted data bit", ~TEST_WORD & AMD_STATUS_DATA_POLLING, status & AMD_STATUS_DATA_POLLING);
	test_check("DQ6 toggles during a word program", program.toggles > 0);
	test_eq_u32("the word reads back", TEST_WORD, FLASH_WORD(sector));
}

static void test_buffer_program(void) {
	uint16_t data[AMD_MAX_BUFFER_WORDS];
	uint32_t address = sector + BUFFER_OFFSET;
	uint32_t last = address + (flash.buffer_words - 1) * 2;

	test_category("Buffer program");
	amd_fill_pattern(data, flash.buffer_words, 0xC3A5);
	stopwatch_t start = amd_start_buffer_program(address, data, flash.buffer_words);
	struct amd_operation program = amd_wait_program(&flash, last, start);
	printf("# %u words, %lu toggles, %lu us\n", flash.buffer_words, program.toggles, program.elapsed_us);
	test_eq_u32("a buffer program completes", AMD_RESULT_DONE, program.result);
	test_check("DQ6 toggles during a buffer program", program.toggles > 0);
	test_check("the buffer reads back", amd_has_words(address, data, flash.buffer_words));
	test_eq_u32("the next buffer stays blank", AMD_BLANK_WORD, FLASH_WORD(last + 2));
}

static void test_unlock_bypass(void) {
	static const uint16_t WORDS[] = { 0x1357, 0x2468 };
	uint32_t address = sector + UNLOCK_BYPASS_OFFSET;

	test_category("Unlock bypass");
	amd_send_command(AMD_CMD_UNLOCK_BYPASS);
	test_check("unlock bypass reads the array", is_other_sector_readable());
	for (uint16_t word = 0; word < ARRAY_SIZE(WORDS); word++) {
		FLASH_WORD(FLASH_BASE) = AMD_CMD_PROGRAM;
		stopwatch_t start = stopwatch_get();
		FLASH_WORD(address + word * 2) = WORDS[word];
		struct amd_operation program = amd_wait_program(&flash, address + word * 2, start);
		test_eq_u32("a program of two cycles completes", AMD_RESULT_DONE, program.result);
	}
	test_check("the words read back", amd_has_words(address, WORDS, ARRAY_SIZE(WORDS)));
	amd_enter_query();
	test_check("the CFI query works in unlock bypass", amd_is_query_visible());
	amd_reset();
	FLASH_WORD(FLASH_BASE) = AMD_CMD_EXIT;
	FLASH_WORD(FLASH_BASE) = AMD_CMD_EXIT_CONFIRM;

	uint32_t next = address + sizeof(WORDS);
	FLASH_WORD(FLASH_BASE) = AMD_CMD_PROGRAM;
	FLASH_WORD(next) = TEST_WORD;
	test_eq_u32("a program needs the unlock cycles after the exit", AMD_BLANK_WORD, FLASH_WORD(next));
	test_check("the exit returns to the array", is_other_sector_readable());
}

static void test_program_suspend(void) {
	uint16_t data[AMD_MAX_BUFFER_WORDS];
	uint32_t address = sector + PROGRAM_SUSPEND_OFFSET;
	uint32_t last = address + (flash.buffer_words - 1) * 2;

	test_category("Program suspend");
	amd_fill_pattern(data, flash.buffer_words, 0x3C5A);
	amd_start_buffer_program(address, data, flash.buffer_words);
	uint16_t running = FLASH_WORD(last) ^ FLASH_WORD(last);
	stopwatch_t issued = stopwatch_get();
	FLASH_WORD(FLASH_BASE) = AMD_CMD_SUSPEND;
	test_check("the program runs before the suspend", (running & AMD_STATUS_TOGGLE) != 0);
	struct amd_operation suspend = amd_wait_program(&flash, other_address, issued);
	test_eq_u32("a suspend stops DQ6", AMD_RESULT_DONE, suspend.result);
	test_check("another sector is readable", is_other_sector_readable());
	amd_send_command(AMD_CMD_AUTOSELECT);
	test_eq_u32("autoselect works", flash.manufacturer, FLASH_WORD(FLASH_BASE));
	amd_reset();
	test_check("a reset of autoselect keeps the suspend", is_other_sector_readable());

	stopwatch_t resumed = stopwatch_get();
	FLASH_WORD(FLASH_BASE) = AMD_CMD_RESUME;
	uint16_t resumed_change = FLASH_WORD(last) ^ FLASH_WORD(last);
	test_check("the program continues after the resume", (resumed_change & AMD_STATUS_TOGGLE) != 0);
	struct amd_operation program = amd_wait_program(&flash, last, resumed);
	test_eq_u32("the resumed program completes", AMD_RESULT_DONE, program.result);
	test_check("the resumed program writes the buffer", amd_has_words(address, data, flash.buffer_words));
}

static void test_erase(void) {
	test_category("Sector erase");
	stopwatch_t start = amd_start_erase(sector);
	uint16_t first = FLASH_WORD(sector);
	uint16_t second = FLASH_WORD(sector);
	struct amd_operation erase = amd_wait_erase(&flash, sector, start);
	printf("# status %04X %04X, %lu toggles, %lu us\n", first, second, erase.toggles, erase.elapsed_us);
	test_eq_u32("a sector erase completes", AMD_RESULT_DONE, erase.result);
	test_eq_u32("DQ7 is low during an erase", 0, first & AMD_STATUS_DATA_POLLING);
	test_check("DQ2 toggles in the erased sector", ((first ^ second) & AMD_STATUS_ERASE_TOGGLE) != 0);
	test_check("the sector is blank", amd_is_blank(sector, flash.sector_size));
	test_check("the previous sector is not changed", is_other_sector_readable());
}

static void test_erase_suspend(bool has_spare_sector, uint32_t spare_sector) {
	uint16_t data[AMD_MAX_BUFFER_WORDS];

	test_category("Erase suspend");
	amd_wait_program(&flash, sector, amd_start_word_program(sector, TEST_WORD));
	amd_start_erase(sector);
	test_check("DQ3 reports the start of the erase", amd_wait_erase_started(sector));
	stopwatch_t issued = stopwatch_get();
	FLASH_WORD(FLASH_BASE) = AMD_CMD_SUSPEND;
	struct amd_operation suspend = amd_wait_program(&flash, sector, issued);
	uint16_t first = FLASH_WORD(sector);
	uint16_t second = FLASH_WORD(sector);
	printf("# suspended: status %04X %04X\n", first, second);
	test_eq_u32("a suspend stops DQ6", AMD_RESULT_DONE, suspend.result);
	test_eq_u32("DQ7 is high in the suspended sector", AMD_STATUS_DATA_POLLING, first & AMD_STATUS_DATA_POLLING);
	test_check("DQ2 toggles in the suspended sector", ((first ^ second) & AMD_STATUS_ERASE_TOGGLE) != 0);
	test_check("another sector is readable", is_other_sector_readable());

	if (has_spare_sector) {
		amd_fill_pattern(data, flash.buffer_words, 0x9617);
		uint32_t last = spare_sector + (flash.buffer_words - 1) * 2;
		stopwatch_t start = amd_start_buffer_program(spare_sector, data, flash.buffer_words);
		struct amd_operation program = amd_wait_program(&flash, last, start);
		test_eq_u32("a program of another sector completes", AMD_RESULT_DONE, program.result);
		test_check("the program writes the data", amd_has_words(spare_sector, data, flash.buffer_words));
	} else {
		test_skip("a program during the suspend", "no second blank sector");
	}

	stopwatch_t resumed = stopwatch_get();
	FLASH_WORD(FLASH_BASE) = AMD_CMD_RESUME;
	struct amd_operation erase = amd_wait_erase(&flash, sector, resumed);
	test_eq_u32("the resumed erase completes", AMD_RESULT_DONE, erase.result);
	test_check("the resumed erase blanks the sector", amd_is_blank(sector, flash.sector_size));
}

int main(void) {
	test_start("AMD flash program and erase");
	if (!amd_open_blank_sector(&flash, &sector))
		return test_finish();
	other_address = sector - sizeof(other_data);
	amd_read_words(other_address, other_data, AMD_SAMPLE_WORDS);

	test_word_program();
	test_buffer_program();
	test_unlock_bypass();
	test_program_suspend();
	test_erase();
	uint32_t spare_sector;
	bool has_spare_sector = amd_find_blank_sector(&flash, sector + flash.sector_size, &spare_sector);
	test_erase_suspend(has_spare_sector, spare_sector);
	if (has_spare_sector)
		amd_check_cleanup(&flash, spare_sector);
	return test_finish();
}
