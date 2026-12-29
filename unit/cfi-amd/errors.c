#include "amd.h"
#include "printf.h"

#define TEST_WORD 0x5AA5
#define OTHER_WORD 0x2468
#define ERROR_BITS (AMD_STATUS_BUFFER_ABORT | AMD_STATUS_TIME_EXCEEDED)
#define DUPLICATE_OFFSET 0x400
#define REPROGRAM_WORD_OFFSET 0x800
#define REPROGRAM_BUFFER_OFFSET 0xC00

enum buffer_error {
	BUFFER_ERROR_COUNT,
	BUFFER_ERROR_PAGE,
	BUFFER_ERROR_CONFIRM,
};

struct buffer_case {
	const char *name;
	enum buffer_error error;
	uint16_t offset;
};

static const struct buffer_case BUFFER_CASES[] = {
	{ "Count over the buffer size", BUFFER_ERROR_COUNT, 0x000 },
	{ "Data in another page", BUFFER_ERROR_PAGE, 0x100 },
	{ "Wrong confirm command", BUFFER_ERROR_CONFIRM, 0x200 },
};

static struct amd_flash flash;

static void send_wrong_buffer(uint32_t page, enum buffer_error error) {
	amd_unlock();
	FLASH_WORD(page) = AMD_CMD_WRITE_TO_BUFFER;
	switch (error) {
		case BUFFER_ERROR_COUNT:
			FLASH_WORD(page) = flash.buffer_words;
			break;

		case BUFFER_ERROR_PAGE:
			FLASH_WORD(page) = 1;
			FLASH_WORD(page) = TEST_WORD;
			FLASH_WORD(page + flash.buffer_words * 2) = OTHER_WORD;
			break;

		case BUFFER_ERROR_CONFIRM:
			FLASH_WORD(page) = 0;
			FLASH_WORD(page) = TEST_WORD;
			FLASH_WORD(page) = 0;
			break;
	}
}

static void test_buffer_abort(uint32_t page, enum buffer_error error) {
	send_wrong_buffer(page, error);
	uint16_t first = FLASH_WORD(page);
	uint16_t second = FLASH_WORD(page);
	printf("# status %04X %04X\n", first, second);
	test_eq_u32("DQ1 reports the abort without DQ5", AMD_STATUS_BUFFER_ABORT, first & ERROR_BITS);
	test_check("DQ6 toggles after the abort", ((first ^ second) & AMD_STATUS_TOGGLE) != 0);
	if (error == BUFFER_ERROR_CONFIRM) {
		test_eq_u32("DQ7 is the inverted data bit", ~TEST_WORD & AMD_STATUS_DATA_POLLING,
			first & AMD_STATUS_DATA_POLLING);
	}

	amd_reset();
	uint16_t change = FLASH_WORD(page) ^ FLASH_WORD(page);
	test_check("a reset without unlock keeps the abort", (change & AMD_STATUS_TOGGLE) != 0);
	amd_send_command(AMD_CMD_RESET);
	test_check("the abort reset leaves both pages blank", amd_is_blank(page, flash.buffer_words * 4));

	uint16_t data = TEST_WORD;
	struct amd_operation program = amd_wait_program(&flash, page, amd_start_buffer_program(page, &data, 1));
	test_eq_u32("the next buffer program completes", AMD_RESULT_DONE, program.result);
	test_eq_u32("the next buffer program writes the data", TEST_WORD, FLASH_WORD(page));
}

static void test_missing_unlock(uint32_t sector) {
	test_category("Missing unlock cycle");
	FLASH_WORD(FLASH_BASE + AMD_UNLOCK_1_ADDRESS * 2) = AMD_CMD_UNLOCK_1;
	FLASH_WORD(FLASH_BASE + AMD_UNLOCK_1_ADDRESS * 2) = AMD_CMD_PROGRAM;
	FLASH_WORD(sector) = TEST_WORD;
	test_eq_u32("nothing is programmed", AMD_BLANK_WORD, FLASH_WORD(sector));
	amd_reset();
}

static void test_duplicate_load(uint32_t address) {
	test_category("Two loads of one word");
	amd_unlock();
	FLASH_WORD(address) = AMD_CMD_WRITE_TO_BUFFER;
	FLASH_WORD(address) = 1;
	FLASH_WORD(address) = 0xAAAA;
	FLASH_WORD(address) = 0x5555;
	stopwatch_t start = stopwatch_get();
	FLASH_WORD(address) = AMD_CMD_PROGRAM_BUFFER;
	struct amd_operation program = amd_wait_program(&flash, address, start);
	test_eq_u32("the program completes", AMD_RESULT_DONE, program.result);
	test_eq_u32("the last data is programmed", 0x5555, FLASH_WORD(address));
	test_eq_u32("the next word stays blank", AMD_BLANK_WORD, FLASH_WORD(address + 2));
	amd_send_command(AMD_CMD_RESET);
}

// The datasheet allows both a failure with DQ5 and a normal end.
static void check_program_over_zero(uint32_t address, uint16_t value, stopwatch_t start) {
	struct amd_operation program = amd_wait_program(&flash, address, start);
	uint16_t status = FLASH_WORD(address);
	printf("# result %u, status %04X, %lu us\n", program.result, status, program.elapsed_us);
	test_check("the program ends or fails", program.result != AMD_RESULT_TIMEOUT);
	if (program.result == AMD_RESULT_FAILED) {
		test_eq_u32("DQ7 stays the inverted data bit", ~value & AMD_STATUS_DATA_POLLING,
			status & AMD_STATUS_DATA_POLLING);
	}
	amd_reset();
	test_eq_u32("a program does not set bits", 0, FLASH_WORD(address));
}

static void test_program_over_zero(uint32_t sector) {
	uint16_t value = 0xAAAA;

	test_category("Word program over zeros");
	uint32_t address = sector + REPROGRAM_WORD_OFFSET;
	amd_wait_program(&flash, address, amd_start_word_program(address, 0x5555));
	check_program_over_zero(address, value, amd_start_word_program(address, value));

	test_category("Buffer program over zeros");
	address = sector + REPROGRAM_BUFFER_OFFSET;
	amd_wait_program(&flash, address, amd_start_word_program(address, 0x5555));
	check_program_over_zero(address, value, amd_start_buffer_program(address, &value, 1));

	struct amd_operation next = amd_wait_program(&flash, address + 4, amd_start_word_program(address + 4, OTHER_WORD));
	test_eq_u32("the next program completes", AMD_RESULT_DONE, next.result);
	test_eq_u32("the next program writes the data", OTHER_WORD, FLASH_WORD(address + 4));
}

int main(void) {
	uint32_t sector;
	test_start("AMD flash errors and recovery");
	if (!amd_open_blank_sector(&flash, &sector))
		return test_finish();

	test_missing_unlock(sector);
	for (uint16_t i = 0; i < ARRAY_SIZE(BUFFER_CASES); i++) {
		test_category(BUFFER_CASES[i].name);
		test_buffer_abort(sector + BUFFER_CASES[i].offset, BUFFER_CASES[i].error);
	}
	test_duplicate_load(sector + DUPLICATE_OFFSET);
	test_program_over_zero(sector);

	test_category("Cleanup");
	amd_check_cleanup(&flash, sector);
	return test_finish();
}
