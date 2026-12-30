#include "dsp/tpu-events.h"
#include "egold.h"
#include "test.h"

#define WINDOW_INDEX 1
#define WINDOW_BASE 0xE000
#define WINDOW_SIZE_2K 3
#define EVENT_WORDS 3
#define TRIGGER_CODE_SHIFT 6
#define TRIGGER_RXON BIT(11)
#define FRAME_US ((uint32_t) TPU_FRAME_TICKS * TPU_TICK_CLOCKS / (CPU_OSC_FREQ / 1000000))

void tpu_init(void) {
	XBUS_XADRS1_(WINDOW_INDEX) = ((WINDOW_BASE >> 8) << XBUS_XADRS1__RGSAD_SHIFT) | WINDOW_SIZE_2K;
	// The timer RAM needs READY.
	XBUS_XBCON1_(WINDOW_INDEX) = XBUS_XBCON1_0 | XBUS_XBCON1__RDYEN;
	TPU_TPARA = 0;
	TPU_TOVF = TPU_FRAME_TICKS - 1;
	TPU_TEAPB = 0;
	TPU_TGERT = 0;
	TPU_TGERB = BIT(0);
}

bool tpu_start_frame(const struct tpu_event *events, uint16_t count) {
	TPU_TPARA = TPU_TPARA_TINI;
	for (uint16_t i = 0; i < count; i++) {
		uint16_t trigger = events[i].code << TRIGGER_CODE_SHIFT;
		TPU_RAM(i * EVENT_WORDS) = 0;
		TPU_RAM(i * EVENT_WORDS + 1) = events[i].time;
		TPU_RAM(i * EVENT_WORDS + 2) = events[i].has_receiver ? trigger | TRIGGER_RXON : trigger;
	}
	TPU_TEAPT = count * EVENT_WORDS;
	TPU_TPARA = TPU_TPARA_TINI | TPU_TPARA_FDIS;

	if (!tpu_wait_for_tick(TPU_FRAME_TICKS / 2))
		return false;
	stopwatch_t start = stopwatch_get();
	while (TPU_TCLT >= TPU_FRAME_TICKS / 2) {
		if (stopwatch_elapsed_us(start) > FRAME_US)
			return test_check("the frame of the GSM timer ends", false);
	}
	return true;
}

bool tpu_wait_for_tick(uint16_t tick) {
	stopwatch_t start = stopwatch_get();
	while (TPU_TCLT < tick) {
		if (stopwatch_elapsed_us(start) > FRAME_US)
			return test_check("the GSM timer runs", false);
	}
	return true;
}

void tpu_stop(void) {
	TPU_TPARA = 0;
}
