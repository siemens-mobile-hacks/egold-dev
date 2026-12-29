#include "amd.h"
#include "printf.h"

#define WORD_SAMPLES 32
#define BUFFER_SAMPLES 8
#define TYPICAL_DIVIDER 8
#define BUFFER_OFFSET 0x1000
#define SHORT_BUFFER_OFFSET 0x2000

struct sample_range {
	uint32_t min_us;
	uint32_t max_us;
	uint32_t total_us;
	bool is_every_done;
};

static const uint16_t SHORT_BUFFER_WORDS[] = { 1, 2, 4, 8 };

static struct amd_flash flash;
static uint32_t sector;

static void add_sample(struct sample_range *range, const struct amd_operation *operation) {
	range->min_us = operation->elapsed_us < range->min_us ? operation->elapsed_us : range->min_us;
	range->max_us = operation->elapsed_us > range->max_us ? operation->elapsed_us : range->max_us;
	range->total_us += operation->elapsed_us;
	range->is_every_done &= operation->result == AMD_RESULT_DONE;
}

static void check_samples(
	const char *name,
	const struct sample_range *range,
	uint16_t count,
	struct amd_limits limits
) {
	printf("# min %lu, mean %lu, max %lu us, CFI typical %lu, max %lu us\n", range->min_us, range->total_us / count,
		range->max_us, limits.typical_us, limits.max_us);
	test_check("every operation completes", range->is_every_done);
	test_check(name, range->min_us >= limits.typical_us / TYPICAL_DIVIDER && range->max_us <= limits.max_us);
}

static void test_word_program(void) {
	struct sample_range range = { .min_us = UINT32_MAX, .is_every_done = true };

	test_category("Word program");
	for (uint16_t i = 0; i < WORD_SAMPLES; i++) {
		uint32_t address = sector + i * 2;
		uint16_t value = 0x5AA5 ^ (i * 0x0F0F);
		struct amd_operation program = amd_wait_program(&flash, address, amd_start_word_program(address, value));
		add_sample(&range, &program);
	}
	check_samples("a word program takes from 1/8 of the CFI typical time to the maximum", &range, WORD_SAMPLES,
		flash.word_program);
}

static struct amd_operation program_buffer(uint32_t address, uint16_t words) {
	uint16_t data[AMD_MAX_BUFFER_WORDS];
	amd_fill_pattern(data, words, 0xA55A);
	stopwatch_t start = amd_start_buffer_program(address, data, words);
	return amd_wait_program(&flash, address + (words - 1) * 2, start);
}

static void test_buffer_program(void) {
	struct sample_range range = { .min_us = UINT32_MAX, .is_every_done = true };

	test_category("Buffer program");
	for (uint16_t i = 0; i < BUFFER_SAMPLES; i++) {
		struct amd_operation program = program_buffer(sector + BUFFER_OFFSET + i * flash.buffer_words * 2,
			flash.buffer_words);
		add_sample(&range, &program);
	}
	check_samples("a buffer program takes from 1/8 of the CFI typical time to the maximum", &range, BUFFER_SAMPLES,
		flash.buffer_program);

	test_category("Short buffer program");
	for (uint16_t i = 0; i < ARRAY_SIZE(SHORT_BUFFER_WORDS); i++) {
		uint16_t words = SHORT_BUFFER_WORDS[i];
		struct amd_operation program = program_buffer(sector + SHORT_BUFFER_OFFSET + i * flash.buffer_words * 2, words);
		printf("# %u words: %lu us\n", words, program.elapsed_us);
		test_eq_u32("a short buffer program completes", AMD_RESULT_DONE, program.result);
	}
}

static void test_erase(const char *name) {
	struct sample_range range = { .min_us = UINT32_MAX, .is_every_done = true };

	test_category(name);
	struct amd_operation erase = amd_wait_erase(&flash, sector, amd_start_erase(sector));
	add_sample(&range, &erase);
	check_samples("an erase takes from 1/8 of the CFI typical time to the maximum", &range, 1, flash.sector_erase);
	test_check("the sector is blank", amd_is_blank(sector, flash.sector_size));
}

int main(void) {
	test_start("AMD flash timing");
	if (!amd_open_blank_sector(&flash, &sector))
		return test_finish();
	test_word_program();
	test_buffer_program();
	test_erase("Erase of a programmed sector");
	test_erase("Erase of a blank sector");
	return test_finish();
}
