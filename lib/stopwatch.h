#pragma once

#include "egold.h"

// The free-running timer T6 is the time base of the tests: 2.46 us per tick, an overflow every 161 ms.
#define STOPWATCH_PRESCALER 4
#define STOPWATCH_DIVIDER (4 << STOPWATCH_PRESCALER)
#define STOPWATCH_CONTROL (GPT_T6CON_T6R | GPT_T6CON_BPS2_DIV4 | (STOPWATCH_PRESCALER << GPT_T6CON_T6I_SHIFT))
#define STOPWATCH_MAX_MS 160

typedef uint16_t stopwatch_t;

static inline void stopwatch_init(void) {
	GPT_T6CON = STOPWATCH_CONTROL;
}

static inline stopwatch_t stopwatch_get(void) {
	return GPT_T6;
}

static inline uint32_t stopwatch_elapsed_us(stopwatch_t start) {
	return (uint32_t) (stopwatch_t) (GPT_T6 - start) * STOPWATCH_DIVIDER / (CPU_OSC_FREQ / 1000000);
}
