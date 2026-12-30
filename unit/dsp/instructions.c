#include "dsp/dsp-hw.h"
#include "dsp/instructions-cases.h"
#include "printf.h"
#include "test.h"

#define RECORD_WORDS DSP_INSTRUCTION_RECORD_WORDS
#define SHARD_CASES 14
#define DONE_INDEX (DSP_INSTRUCTION_DONE_ADDRESS - TEAK_SHARED_RAM_BASE)

_Static_assert(DSP_INSTRUCTION_RESULT_ADDRESS == TEAK_SHARED_RAM_BASE, "The records start in another place");
_Static_assert((DSP_INSTRUCTION_CASE_COUNT + SHARD_CASES - 1) / SHARD_CASES == DSP_INSTRUCTION_SHARD_COUNT,
	"The images have another number of cases");

extern dsp_image_t dsp_instruction_images[];
#ifndef DSP_CAPTURE
extern const uint16_t __huge dsp_instruction_golden[];
#endif

static void print_words(const uint16_t *words) {
	for (uint16_t i = 0; i < RECORD_WORDS; i++)
		printf(" %04X", words[i]);
	printf("\n");
}

static bool check_case(uint16_t number, const uint16_t *record) {
#ifdef DSP_CAPTURE
	printf("# DSPCASE %u", number);
	print_words(record);
	return true;
#else
	const uint16_t __huge *golden = &dsp_instruction_golden[(uint32_t) number * RECORD_WORDS];
	uint16_t expected[RECORD_WORDS];
	bool is_equal = true;
	for (uint16_t i = 0; i < RECORD_WORDS; i++) {
		expected[i] = golden[i];
		is_equal = is_equal && expected[i] == record[i];
	}
	if (is_equal)
		return true;
	printf("# case %u, see instructions-cases.txt\n# expected:", number);
	print_words(expected);
	printf("# actual:  ");
	print_words(record);
	return false;
#endif
}

static uint16_t check_shard(uint16_t first) {
	uint16_t failures = 0;
	for (uint16_t i = 0; i < SHARD_CASES && first + i < DSP_INSTRUCTION_CASE_COUNT; i++) {
		uint16_t record[RECORD_WORDS];
		for (uint16_t word = 0; word < RECORD_WORDS; word++)
			record[word] = DSP_HW_SHARED[i * RECORD_WORDS + word];
		if (!check_case(first + i, record))
			failures++;
		test_watchdog_reset();
	}
	return failures;
}

int main(void) {
	test_start("DSP instructions");
	dsp_image_t *image = dsp_instruction_images;
	uint16_t failures = 0;
	for (uint16_t shard = 0; shard < DSP_INSTRUCTION_SHARD_COUNT; shard++) {
		if (!dsp_hw_reset())
			return test_finish();
		image = dsp_hw_execute_image(image, DONE_INDEX);
		if (image == NULL) {
			printf("# image %u\n", shard);
			test_check("the program ends", false);
			return test_finish();
		}
		failures += check_shard(shard * SHARD_CASES);
	}
	test_eq_u32("cases with another result", 0, failures);
	return test_finish();
}
