#include "dsp/tpu-events.h"
#include "egold.h"
#include "printf.h"
#include "test.h"

#define WRITE_TICK 1000
#define EVENT_TICK 3000
#define SHORT_COUNT 4999
#define LONG_COUNT 14999
#define OFFSET_COUNT 2000
#define FRAME_COUNT (TPU_FRAME_TICKS - 1)
#define TICK_NS (TPU_TICK_CLOCKS * 1000UL / (CPU_OSC_FREQ / 1000000))
#define FRAME_US (TPU_FRAME_TICKS * TICK_NS / 1000)
// A read of the counter lasts more than one tick.
#define POLL_TICKS 4

struct frame_case {
	const char *name;
	volatile uint16_t __sfr *reg;
	uint16_t value;
	// The last counts of the frame with the write and of the next frames.
	uint16_t last_counts[3];
};

static const struct frame_case FRAME_CASES[] = {
	{ "no change", &TPU_TOVF, FRAME_COUNT, { FRAME_COUNT, FRAME_COUNT, FRAME_COUNT } },
	{ "a shorter frame", &TPU_TCOR, SHORT_COUNT, { SHORT_COUNT, FRAME_COUNT, FRAME_COUNT } },
	{ "a longer frame", &TPU_TCOR, LONG_COUNT, { LONG_COUNT, FRAME_COUNT, FRAME_COUNT } },
	{ "a shorter next frame", &TPU_TCOR, TPU_TCOR_CTRL | SHORT_COUNT, { FRAME_COUNT, SHORT_COUNT, FRAME_COUNT } },
	{ "a skipped reset", &TPU_TFSKIP, TPU_TFSKIP_SKIPC, { 2 * TPU_FRAME_TICKS - 1, FRAME_COUNT, FRAME_COUNT } },
	{ "a skipped next reset", &TPU_TFSKIP, TPU_TFSKIP_SKIPN, { FRAME_COUNT, 2 * TPU_FRAME_TICKS - 1, FRAME_COUNT } },
	{ "two skipped resets", &TPU_TFSKIP, TPU_TFSKIP_SKIPC | TPU_TFSKIP_SKIPN,
		{ 3 * TPU_FRAME_TICKS - 1, FRAME_COUNT, FRAME_COUNT } },
	// The counter restarts when the free running counter behind it reaches the offset.
	{ "an offset", &TPU_TOFFSET, OFFSET_COUNT, { OFFSET_COUNT - 1, FRAME_COUNT, FRAME_COUNT } },
	{ "the end of the offset", &TPU_TOFFSET, 0, { FRAME_COUNT - OFFSET_COUNT, FRAME_COUNT, FRAME_COUNT } },
};

static volatile uint16_t __sfr *const NODES[] = { &ITC_IC64, &ITC_IC65, &ITC_IC66, &ITC_IC67, &ITC_IC77, &ITC_IC78 };

static uint16_t get_requests(void) {
	uint16_t requests = 0;
	for (uint16_t i = 0; i < ARRAY_SIZE(NODES); i++) {
		if ((*NODES[i] & ITC_IC_IR) != 0)
			requests |= BIT(i);
	}
	return requests;
}

static void clear_requests(void) {
	for (uint16_t i = 0; i < ARRAY_SIZE(NODES); i++)
		*NODES[i] = 0;
}

static void wait_for_frame_start(void) {
	tpu_wait_for_tick(TPU_FRAME_TICKS / 2);
	stopwatch_t start = stopwatch_get();
	while (TPU_TCLT >= TPU_FRAME_TICKS / 2 && stopwatch_elapsed_us(start) < FRAME_US) {
	}
}

static uint16_t wait_for_last_count(void) {
	uint16_t last = TPU_TCLT;
	uint16_t count;
	stopwatch_t start = stopwatch_get();
	while ((count = TPU_TCLT) >= last && stopwatch_elapsed_us(start) < 4 * FRAME_US)
		last = count;
	return last;
}

static void test_registers(void) {
	test_category("Registers");
	test_eq_u32("the module identifies itself", 0xAF01, TPU_ID);
	TPU_TINT1 = 0x1234;
	test_eq_u32("a compare value reads back", 0x1234, TPU_TINT1);
	TPU_TINT1 = TPU_TINT1_TINT;
}

static void test_compares(void) {
	test_category("Compare interrupts");
	TPU_TEAPT = 0;
	TPU_TINT1 = EVENT_TICK;
	TPU_TINT2 = 2 * EVENT_TICK;
	TPU_TPARA = TPU_TPARA_TINI;
	wait_for_frame_start();
	clear_requests();
	tpu_wait_for_tick(EVENT_TICK - 4 * POLL_TICKS);
	uint16_t before = get_requests();
	tpu_wait_for_tick(EVENT_TICK + POLL_TICKS);
	uint16_t after_first = get_requests();
	tpu_wait_for_tick(2 * EVENT_TICK + POLL_TICKS);
	uint16_t after_second = get_requests();
	test_eq_u32("no request before the first value", 0, before);
	test_eq_u32("TINT1 raises its node", BIT(0), after_first);
	test_eq_u32("TINT2 raises its node", BIT(0) | BIT(1), after_second);
	TPU_TINT1 = TPU_TINT1_TINT;
	TPU_TINT2 = TPU_TINT2_TINT;
	clear_requests();
	test_delay_us(2 * FRAME_US);
	test_eq_u32("a value after the end of the frame raises nothing", 0, get_requests());
	tpu_stop();
}

static void test_event_interrupts(void) {
	test_category("Event interrupts");
	for (uint16_t i = 0; i <= TPU_EVENT_GP3 - TPU_EVENT_GP0; i++) {
		const struct tpu_event event = { EVENT_TICK, (enum tpu_event_code) (TPU_EVENT_GP0 + i), false };
		if (!tpu_start_frame(&event, 1))
			return;
		clear_requests();
		tpu_wait_for_tick(EVENT_TICK + POLL_TICKS);
		printf("# event %u\n", event.code);
		test_eq_u32("the event raises only its node", BIT(2 + i), get_requests());
		tpu_stop();
	}
}

static void test_frames(void) {
	test_category("Frame length");
	TPU_TEAPT = 0;
	TPU_TPARA = TPU_TPARA_TINI;
	for (uint16_t i = 0; i < ARRAY_SIZE(FRAME_CASES); i++) {
		const struct frame_case *item = &FRAME_CASES[i];
		uint16_t last_counts[ARRAY_SIZE(item->last_counts)];
		wait_for_frame_start();
		tpu_wait_for_tick(WRITE_TICK);
		*item->reg = item->value;
		for (uint16_t frame = 0; frame < ARRAY_SIZE(last_counts); frame++)
			last_counts[frame] = wait_for_last_count();

		bool is_ok = true;
		for (uint16_t frame = 0; frame < ARRAY_SIZE(last_counts); frame++) {
			uint16_t expected = item->last_counts[frame];
			is_ok = is_ok && test_in_range(last_counts[frame], expected - POLL_TICKS, expected);
		}
		printf("# %u %u %u\n", last_counts[0], last_counts[1], last_counts[2]);
		test_check(item->name, is_ok);
	}
	tpu_stop();
}

int main(void) {
	test_start("TPU");
	tpu_init();
	test_registers();
	test_compares();
	test_event_interrupts();
	test_frames();
	return test_finish();
}
