#include "loopback.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define WORDS 4
#define TICK_CLOCKS 4
#define TIMER_CONTROL (GPT_T6CON_T6R | GPT_T6CON_BPS2_DIV4)
#define TIMEOUT_TICKS 60000
#define TOLERANCE_PERCENT 1
// The loop that waits for the requests runs from the external memory.
#define POLL_CLOCKS 160
#define SETTLE_US 1000

struct clock_case {
	const char *name;
	uint16_t ssc_clock;
	uint16_t divider;
	uint16_t reload;
	uint16_t bits;
};

struct word_times {
	uint32_t first_clocks;
	uint32_t next_clocks;
};

static const struct clock_case CASES[] = {
	{ "BR = 255", CGU_MOD_CLK_SSC_DIV1_01, 1, 255, 16 },
	{ "BR = 31", CGU_MOD_CLK_SSC_DIV1_01, 1, 31, 16 },
	{ "BR = 1023", CGU_MOD_CLK_SSC_DIV1_01, 1, 1023, 16 },
	{ "8-bit words", CGU_MOD_CLK_SSC_DIV1_01, 1, 255, 8 },
	{ "2-bit words", CGU_MOD_CLK_SSC_DIV1_01, 1, 255, 2 },
	{ "module clock / 2", CGU_MOD_CLK_SSC_DIV2, 2, 255, 16 },
	{ "module clock, value 2", CGU_MOD_CLK_SSC_DIV1_10, 1, 255, 16 },
	{ "module clock, value 3", CGU_MOD_CLK_SSC_DIV1_11, 1, 255, 16 },
};

static bool wait_for_request(volatile uint16_t __sfr *control, uint16_t start) {
	while (!(*control & ITC_IC_IR)) {
		if ((uint16_t) (GPT_T6 - start) > TIMEOUT_TICKS)
			return false;
	}
	*control &= ~ITC_IC_IR;
	return true;
}

// The next word is written in time, so that only the first word starts on an idle line.
static bool measure_words(struct word_times *times) {
	uint16_t first = 0;
	GPT_T6CON = TIMER_CONTROL;
	SSC_TB = 0x5555;
	uint16_t start = GPT_T6;
	bool is_complete = true;
	for (uint16_t index = 0; index < WORDS && is_complete; index++) {
		is_complete = wait_for_request(&IRQ_CONTROL(SSC_TX_IRQ), start);
		if (index + 1 < WORDS)
			SSC_TB = 0x5555;
		is_complete = is_complete && wait_for_request(&IRQ_CONTROL(SSC_RX_IRQ), start);
		if (index == 0)
			first = GPT_T6 - start;
	}
	uint16_t last = GPT_T6 - start;
	stopwatch_init();
	times->first_clocks = (uint32_t) first * TICK_CLOCKS;
	times->next_clocks = (uint32_t) (last - first) * TICK_CLOCKS / (WORDS - 1);
	return is_complete;
}

static void check_times(const char *name, bool is_complete, const struct word_times *times, uint32_t half_bit, uint16_t bits) {
	uint32_t word = half_bit * 2 * bits;
	uint32_t tolerance = word * TOLERANCE_PERCENT / 100 + TICK_CLOCKS;
	test_category(name);
	printf("# the first word %lu clocks, the next ones %lu, expected %lu and %lu\n", times->first_clocks, times->next_clocks,
		word + half_bit, word);
	test_check("the words are received", is_complete);
	test_check("a word takes its bits", test_in_range(times->next_clocks, word - tolerance, word + tolerance));
	test_check("a word on an idle line takes half a bit more",
		test_in_range(times->first_clocks, word + half_bit - TICK_CLOCKS, word + half_bit + POLL_CLOCKS));
}

static void test_case(const struct clock_case *clock) {
	struct word_times times;
	uint16_t saved = CGU_MOD_CLK;
	CGU_MOD_CLK = (saved & ~CGU_MOD_CLK_SSC) | clock->ssc_clock;
	ssc_loopback_start(clock->bits - 1, clock->reload);
	bool is_complete = measure_words(&times);
	ssc_loopback_stop();
	CGU_MOD_CLK = saved;
	check_times(clock->name, is_complete, &times, (uint32_t) (clock->reload + 1) * clock->divider, clock->bits);
}

static void test_reload_while_enabled(void) {
	struct word_times times;
	uint16_t saved = CGU_MOD_CLK;
	CGU_MOD_CLK = (saved & ~CGU_MOD_CLK_SSC) | CGU_MOD_CLK_SSC_DIV1_01;
	ssc_loopback_start(SSC_CON_BM_16, 0);
	SSC_BR = 255;
	bool is_complete = measure_words(&times);
	ssc_loopback_stop();
	CGU_MOD_CLK = saved;
	check_times("BR written while the SSC is enabled", is_complete, &times, 256, 16);
}

// T6 has the module clock too, so the word has the same number of clocks.
static void test_core_clock(const char *name, uint16_t mask, uint16_t value) {
	struct word_times times;
	uint16_t saved_modules = CGU_MOD_CLK;
	uint16_t saved_core = CGU_CORE_CLK;
	CGU_MOD_CLK = (saved_modules & ~CGU_MOD_CLK_SSC) | CGU_MOD_CLK_SSC_DIV1_01;
	CGU_CORE_CLK = (saved_core & ~mask) | value;
	test_delay_us(SETTLE_US);
	ssc_loopback_start(SSC_CON_BM_16, 255);
	bool is_complete = measure_words(&times);
	ssc_loopback_stop();
	CGU_CORE_CLK = saved_core;
	test_delay_us(SETTLE_US);
	CGU_MOD_CLK = saved_modules;
	check_times(name, is_complete, &times, 256, 16);
}

int main(void) {
	test_start("SSC clock");
	for (uint16_t index = 0; index < ARRAY_SIZE(CASES); index++)
		test_case(&CASES[index]);
	test_reload_while_enabled();
	test_core_clock("core clock / 2", CGU_CORE_CLK_DIV, CGU_CORE_CLK_DIV_DIV2);
	test_core_clock("clock of all modules / 2", CGU_CORE_CLK_MODULE_CLK, CGU_CORE_CLK_MODULE_CLK_DIV2);
	return test_finish();
}
