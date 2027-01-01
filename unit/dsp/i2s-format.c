#include "dsp/dsp-hw.h"
#include "test.h"

#define PIN_MASK(gpio) (1U << ((gpio) & 15))
#define PIN_DATA PIN_MASK(GPIO_I2SDAO)
#define PIN_CLOCK PIN_MASK(GPIO_I2SCAO)
#define PIN_WORD_SELECT PIN_MASK(GPIO_I2SWAO)
#define I2S_PINS (PIN_DATA | PIN_CLOCK | PIN_WORD_SELECT)

#define BUFFER_SAMPLES 32
#define WORD_BITS 16
#define WORD0 0xA5C3
#define WORD1 0x3C96
#define START_DELAY_US 2000
// About two frames of the slowest rate.
#define LINE_SAMPLES 1800

struct format_case {
	const char *name;
	uint16_t alignment;
	uint16_t delay_bits;
};

struct line_word {
	uint16_t value;
	uint16_t bits;
};

static const struct format_case FORMAT_CASES[] = {
	{ "The first bit comes one clock after the word select edge", 0, 1 },
	{ "The first bit comes with the word select edge", TEAK_I2S_CTRL_LEFT_ALIGNED, 0 },
};

static uint16_t lines[LINE_SAMPLES];

static void capture_lines(void) {
	uint16_t *line = lines;
	for (uint16_t i = 0; i < LINE_SAMPLES; i++)
		*line++ = PORT_P4;
}

static bool is_rising_clock(uint16_t i) {
	return !(lines[i - 1] & PIN_CLOCK) && (lines[i] & PIN_CLOCK);
}

// Reads the first whole word that begins with the given level of the word select line.
static struct line_word find_word(uint16_t word_select, uint16_t delay_bits) {
	struct line_word word = { 0, 0 };
	uint16_t skip_bits = delay_bits;
	bool is_found = false;
	uint16_t previous = word_select;
	for (uint16_t i = 1; i < LINE_SAMPLES && word.bits < WORD_BITS; i++) {
		if (!is_rising_clock(i))
			continue;
		uint16_t level = lines[i] & PIN_WORD_SELECT;
		if (level == word_select && previous != word_select)
			is_found = true;
		previous = level;
		if (!is_found)
			continue;
		if (skip_bits) {
			skip_bits--;
			continue;
		}
		word.value = (word.value << 1) | ((lines[i] & PIN_DATA) != 0);
		word.bits++;
	}
	return word;
}

// The number of clocks between two edges of the word select line.
static uint16_t count_word_clocks(void) {
	uint16_t edges = 0;
	uint16_t clocks = 0;
	uint16_t previous = lines[0] & PIN_WORD_SELECT;
	for (uint16_t i = 1; i < LINE_SAMPLES && edges < 2; i++) {
		if (!is_rising_clock(i))
			continue;
		uint16_t level = lines[i] & PIN_WORD_SELECT;
		if (level != previous)
			edges++;
		previous = level;
		if (edges == 1)
			clocks++;
	}
	return clocks;
}

static uint16_t count_data_changes(uint16_t clock_level) {
	uint16_t changes = 0;
	for (uint16_t i = 1; i < LINE_SAMPLES; i++) {
		if (((lines[i] ^ lines[i - 1]) & PIN_DATA) && (lines[i] & PIN_CLOCK) == clock_level)
			changes++;
	}
	return changes;
}

static void test_format(const struct format_case *format_case) {
	test_category(format_case->name);
	uint16_t control = TEAK_I2S_CTRL_I2SON | TEAK_I2S_CTRL_PERIOD_CLOCKS_3264 | TEAK_I2S_CTRL_DIV_DIV4 |
		format_case->alignment;
	dsp_hw_write_data(TEAK_I2S_CTRL, 0);
	dsp_hw_write_data(TEAK_I2S_CTRL, control);
	for (uint16_t i = 0; i < BUFFER_SAMPLES; i++) {
		dsp_hw_write_data(TEAK_I2S_DATA0, WORD0);
		dsp_hw_write_data(TEAK_I2S_DATA1, WORD1);
	}
	dsp_hw_write_data(TEAK_I2S_CTRL, control | TEAK_I2S_CTRL_I2STXSTART);
	test_delay_us(START_DELAY_US);
	capture_lines();
	dsp_hw_write_data(TEAK_I2S_CTRL, 0);

	struct line_word word0 = find_word(PIN_WORD_SELECT, format_case->delay_bits);
	struct line_word word1 = find_word(0, format_case->delay_bits);
	test_eq_u32("the clocks of a word", WORD_BITS, count_word_clocks());
	test_eq_u32("the bits of the channel 0", WORD_BITS, word0.bits);
	test_eq_u32("the channel 0, word select high", WORD0, word0.value);
	test_eq_u32("the bits of the channel 1", WORD_BITS, word1.bits);
	test_eq_u32("the channel 1, word select low", WORD1, word1.value);
	test_check("the data change while the clock is low", count_data_changes(0) != 0);
	test_eq_u32("the data keep while the clock is high", 0, count_data_changes(PIN_CLOCK));
}

int main(void) {
	test_start("DSP audio output format");
	if (!dsp_hw_reset())
		return test_finish();

	uint16_t function0 = PORT_P4ALT0;
	uint16_t function1 = PORT_P4ALT1;
	uint16_t direction = PORT_DP4;
	PORT_DP4 = direction & ~I2S_PINS;
	PORT_P4ALT1 = function1 | I2S_PINS;
	PORT_P4ALT0 = function0 | I2S_PINS;
	for (uint16_t i = 0; i < ARRAY_SIZE(FORMAT_CASES); i++)
		test_format(&FORMAT_CASES[i]);
	PORT_P4ALT0 = function0;
	PORT_P4ALT1 = function1;
	PORT_DP4 = direction;
	return test_finish();
}
