#include "dsp/dsp-hw.h"
#include "dsp/interrupts.inc"
#include "test.h"

#define DONE_INDEX (TEAK_SHARED_RAM_SIZE - 1)
#define LOG_WORDS 5
#define LINE(number) (0xE000 + (number))
#define MAIN_CONTEXT 0x1111
#define SHADOW_CONTEXT 0x2222

struct step {
	const char *name;
	uint16_t number;
	uint16_t records;
	uint16_t log[4][LOG_WORDS];
};

// A record of a handler: the line, a1h, r5, the flags before and after the acknowledgement.
static const struct step STEPS[] = {
	{ "a request without the enable bit waits", 0xF001, 0, { { 0 } } },
	{ "the enable bit delivers the request", 0xF002, 1, {
		{ LINE(2), MAIN_CONTEXT, 0, 0x8000, 0 },
	} },
	{ "the line 0 is the first, the line 2 is the last", 0xF003, 3, {
		{ LINE(0), SHADOW_CONTEXT, 0, 1, 0 },
		{ LINE(1), MAIN_CONTEXT, 0, 1, 0 },
		{ LINE(2), MAIN_CONTEXT, 0, 0x8000, 0 },
	} },
	{ "a line that the core masks waits", 0xF004, 0, { { 0 } } },
	{ "the mask bit of the core delivers the request", 0xF104, 1, {
		{ LINE(0), SHADOW_CONTEXT, 0, 1, 0 },
	} },
	{ "the interrupt comes before the repeated instruction", 0xF005, 1, {
		{ LINE(0), SHADOW_CONTEXT, 0, 1, 0 },
	} },
	{ "each turn of a block repeat takes its interrupt", 0xF006, 4, {
		{ LINE(0), SHADOW_CONTEXT, 1, 1, 0 },
		{ LINE(0), SHADOW_CONTEXT, 2, 1, 0 },
		{ LINE(0), SHADOW_CONTEXT, 3, 1, 0 },
		{ LINE(0), SHADOW_CONTEXT, 4, 1, 0 },
	} },
};

int main(void) {
	test_start("DSP interrupts");
	if (!dsp_hw_reset())
		return test_finish();
	if (!test_check("the program ends", dsp_hw_execute_image(DSP_INTERRUPTS_IMAGE, DONE_INDEX) != NULL))
		return test_finish();

	volatile uint16_t __sfr *log = DSP_HW_SHARED;
	for (uint16_t i = 0; i < ARRAY_SIZE(STEPS); i++) {
		const struct step *step = &STEPS[i];
		test_category(step->name);
		test_eq_u32("the step starts", step->number, *log++);
		for (uint16_t record = 0; record < step->records; record++) {
			uint16_t words[LOG_WORDS];
			for (uint16_t word = 0; word < LOG_WORDS; word++)
				words[word] = *log++;
			test_eq_memory("the record of the handler", step->log[record], words, sizeof(words));
		}
	}
	test_category("End");
	test_eq_u32("the block repeat ends after four turns", 4, *log++);
	test_eq_u32("there are no more interrupts", 0xFFFF, *log);
	return test_finish();
}
