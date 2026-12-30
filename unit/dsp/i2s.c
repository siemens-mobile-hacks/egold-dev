#include "dsp/dsp-hw.h"
#include "test.h"

#define BUFFER_SAMPLES 32
#define TOLERANCE_US 300
#define TIMEOUT_US 40000

struct rate_case {
	const char *name;
	uint16_t rate;
	uint16_t sample_clocks;
};

static const struct rate_case RATE_CASES[] = {
	{ "3264 clocks per sample", TEAK_I2S_CTRL_RATE_CLOCKS_3264, 3264 },
	{ "6528 clocks per sample", TEAK_I2S_CTRL_RATE_CLOCKS_6528, 6528 },
	{ "13056 clocks per sample", TEAK_I2S_CTRL_RATE_CLOCKS_13056, 13056 },
};

static uint16_t get_level(uint16_t data_register) {
	uint16_t position = dsp_hw_read_data(data_register);
	uint16_t write = (position & TEAK_I2S_DATA0_WRADDR) >> TEAK_I2S_DATA0_WRADDR_SHIFT;
	uint16_t read = (position & TEAK_I2S_DATA0_RDADDR) >> TEAK_I2S_DATA0_RDADDR_SHIFT;
	return (write - read) & (BUFFER_SAMPLES - 1);
}

// The reset of the DSP does not reset the positions of the buffers.
static void fill_buffers(void) {
	uint16_t missing0 = BUFFER_SAMPLES - get_level(TEAK_I2S_DATA0);
	uint16_t missing1 = BUFFER_SAMPLES - get_level(TEAK_I2S_DATA1);
	for (uint16_t i = 0; i < missing0; i++)
		dsp_hw_write_data(TEAK_I2S_DATA0, 0);
	for (uint16_t i = 0; i < missing1; i++)
		dsp_hw_write_data(TEAK_I2S_DATA1, 0);
}

static void write_samples(uint16_t count) {
	for (uint16_t i = 0; i < count; i++) {
		dsp_hw_write_data(TEAK_I2S_DATA0, 0);
		dsp_hw_write_data(TEAK_I2S_DATA1, 0);
	}
}

static bool wait_for_interrupt(void) {
	stopwatch_t start = stopwatch_get();
	while (!(dsp_hw_read_data(TEAK_INT_FINT0) & TEAK_INT_FINT0_I2STX)) {
		if (stopwatch_elapsed_us(start) >= TIMEOUT_US)
			return false;
	}
	return true;
}

static void start_output(uint16_t rate, uint16_t level) {
	uint16_t control = TEAK_I2S_CTRL_I2SON | TEAK_I2S_CTRL_UNK3 | rate | (level << TEAK_I2S_CTRL_INTLEVEL_SHIFT);
	dsp_hw_write_data(TEAK_I2S_CTRL, 0);
	dsp_hw_write_data(TEAK_I2S_CTRL, control);
	fill_buffers();
	dsp_hw_write_data(TEAK_INT_RINT0, TEAK_INT_RINT0_I2STX);
	dsp_hw_write_data(TEAK_I2S_CTRL, control | TEAK_I2S_CTRL_I2STXSTART);
}

// Without new samples the unit repeats the buffer, so the interrupt comes once in a turn.
static void test_rate(const struct rate_case *rate_case) {
	test_category(rate_case->name);
	start_output(rate_case->rate, BUFFER_SAMPLES / 4);
	bool has_first = wait_for_interrupt();
	stopwatch_t start = stopwatch_get();
	dsp_hw_write_data(TEAK_INT_RINT0, TEAK_INT_RINT0_I2STX);
	bool has_second = wait_for_interrupt();
	uint32_t elapsed = stopwatch_elapsed_us(start);
	uint32_t expected = (uint32_t) BUFFER_SAMPLES * rate_case->sample_clocks / (CPU_OSC_FREQ / 1000000);
	test_check("the interrupt comes", has_first);
	test_check("the interrupt repeats", has_second);
	test_check("the time of a turn", test_in_range(elapsed, expected - TOLERANCE_US, expected + TOLERANCE_US));
}

static void test_level(uint16_t level) {
	test_category("Interrupt level");
	start_output(TEAK_I2S_CTRL_RATE_CLOCKS_13056, level);
	bool has_interrupt = wait_for_interrupt();
	uint16_t rest0 = get_level(TEAK_I2S_DATA0);
	uint16_t rest1 = get_level(TEAK_I2S_DATA1);
	test_check("the interrupt comes", has_interrupt);
	test_eq_u32("the rest of the channel 0", level * 2, rest0);
	test_eq_u32("the rest of the channel 1", level * 2, rest1);
}

static void test_positions(void) {
	test_category("Buffer positions");
	dsp_hw_write_data(TEAK_I2S_CTRL, TEAK_I2S_CTRL_I2SON);
	uint16_t level = get_level(TEAK_I2S_DATA0);
	write_samples(3);
	test_eq_u32("each write adds a sample", (level + 3) & (BUFFER_SAMPLES - 1), get_level(TEAK_I2S_DATA0));
	dsp_hw_reset();
	test_eq_u32("a reset of the DSP keeps the positions", (level + 3) & (BUFFER_SAMPLES - 1),
		get_level(TEAK_I2S_DATA0));
	test_eq_u32("a reset of the DSP keeps the control", TEAK_I2S_CTRL_I2SON, dsp_hw_read_data(TEAK_I2S_CTRL));
}

int main(void) {
	test_start("DSP audio output");
	if (!dsp_hw_reset())
		return test_finish();
	test_positions();
	for (uint16_t i = 0; i < ARRAY_SIZE(RATE_CASES); i++)
		test_rate(&RATE_CASES[i]);
	test_level(0);
	test_level(4);
	test_level(12);
	dsp_hw_write_data(TEAK_I2S_CTRL, 0);
	return test_finish();
}
