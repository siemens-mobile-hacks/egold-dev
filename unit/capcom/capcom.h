#pragma once

#include "egold.h"

#define CAPCOM_TIMERS 2
#define CAPCOM_CHANNELS 8
// The last channel has no interrupt node.
#define CAPCOM_CHANNEL_IRQS 7

// Both units have the same fields, so the tests use the field macros of CAPCOM1.
struct capcom {
	const char *name;
	volatile uint16_t __sfr *timers[CAPCOM_TIMERS];
	volatile uint16_t __sfr *reloads[CAPCOM_TIMERS];
	volatile uint16_t __sfr *channels;
	volatile uint16_t __sfr *timer_control;
	volatile uint16_t __sfr *modes[2];
	volatile uint16_t __sfr *double_register;
	volatile uint16_t __sfr *output;
	volatile uint16_t __sfr *single_event_mode;
	volatile uint16_t __sfr *single_event_enable;
	volatile uint16_t __sfr *timer_irqs[CAPCOM_TIMERS];
	volatile uint16_t __sfr *channel_irqs[CAPCOM_CHANNEL_IRQS];
};

extern const struct capcom CAPCOMS[2];

void capcom_reset(const struct capcom *capcom);
void capcom_set_mode(const struct capcom *capcom, uint16_t channel, uint16_t mode);
