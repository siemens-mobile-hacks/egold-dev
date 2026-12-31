#pragma once

#include <stdbool.h>
#include <stdint.h>

// The GSM timer sends these events to the DSP. The numbers 1-4 are the same as in the GSM Timer Decoder of the PMB7870.
enum tpu_event_code {
	TPU_EVENT_NONE = 0,
	TPU_EVENT_EQON = 1,
	TPU_EVENT_MONON = 2,
	TPU_EVENT_SCON = 3,
	TPU_EVENT_FCON = 4,
	TPU_EVENT_MONON2 = 5,
	TPU_EVENT_WINDOW_OFF = 6,
	TPU_EVENT_TXON = 7,
	TPU_EVENT_TXOFF = 8,
	// The events 9-12 raise interrupts of the MCU.
	TPU_EVENT_GP0 = 9,
	TPU_EVENT_GP3 = 12,
	TPU_EVENT_DSP14 = 14,
	TPU_EVENT_DSP15 = 15,
};

struct tpu_event {
	uint16_t time;
	enum tpu_event_code code;
	bool has_receiver;
};

// The length of a tick is 6 clocks of the 26 MHz oscillator after a reset.
#define TPU_TICK_CLOCKS 6
#define TPU_FRAME_TICKS 10000

void tpu_init(void);
// Fills the timer RAM and returns at the start of the second frame.
// The timer reads the first event ahead, so the first frame still starts with the first event of the old table.
// All outputs to the RF part stay low.
bool tpu_start_frame(const struct tpu_event *events, uint16_t count);
bool tpu_wait_for_tick(uint16_t tick);
void tpu_stop(void);
