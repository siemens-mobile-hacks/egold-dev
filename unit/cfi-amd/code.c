#include "amd.h"

#define CODE_WORDS 2

static const uint16_t FIRST_CODE[CODE_WORDS] = {
	0x14E0, // mov r4, #1
	0x00DB, // rets
};

static const uint16_t SECOND_CODE[CODE_WORDS] = {
	0x24E0, // mov r4, #2
	0x00DB, // rets
};

static struct amd_flash flash;

static void program_code(uint32_t sector, const uint16_t *code) {
	bool is_every_done = true;
	for (uint16_t word = 0; word < CODE_WORDS; word++) {
		uint32_t address = sector + word * 2;
		struct amd_operation program = amd_wait_program(&flash, address, amd_start_word_program(address, code[word]));
		is_every_done &= program.result == AMD_RESULT_DONE;
	}
	test_check("the code is programmed", is_every_done);
}

static uint16_t call_code(uint32_t address) {
	return ((uint16_t (*)(void)) address)();
}

int main(void) {
	uint32_t sector;
	test_start("AMD flash code rewrite");
	if (!amd_open_blank_sector(&flash, &sector))
		return test_finish();

	program_code(sector, FIRST_CODE);
	test_eq_u32("the code runs from the flash", 1, call_code(sector));
	amd_check_cleanup(&flash, sector);
	program_code(sector, SECOND_CODE);
	test_eq_u32("the new code runs after the rewrite", 2, call_code(sector));
	amd_check_cleanup(&flash, sector);
	return test_finish();
}
