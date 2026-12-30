#include "capcom.h"
#include "irq.h"

#define MODE_BITS 4
#define CHANNELS_PER_REGISTER 4

#define CAPCOM_UNIT(unit) { \
	.name = #unit, \
	.timers = { &unit ## _T0, &unit ## _T1 }, \
	.reloads = { &unit ## _T0REL, &unit ## _T1REL }, \
	.channels = &unit ## _CC0, \
	.timer_control = &unit ## _T01CON, \
	.modes = { &unit ## _CCM0, &unit ## _CCM1 }, \
	.double_register = &unit ## _DRM, \
	.output = &unit ## _OUT, \
	.single_event_mode = &unit ## _SEM, \
	.single_event_enable = &unit ## _SEE, \
	.timer_irqs = { &IRQ_CONTROL(unit ## _T0_IRQ), &IRQ_CONTROL(unit ## _T1_IRQ) }, \
	.channel_irqs = { \
		&IRQ_CONTROL(unit ## _CC0_IRQ), &IRQ_CONTROL(unit ## _CC1_IRQ), \
		&IRQ_CONTROL(unit ## _CC2_IRQ), &IRQ_CONTROL(unit ## _CC3_IRQ), \
		&IRQ_CONTROL(unit ## _CC4_IRQ), &IRQ_CONTROL(unit ## _CC5_IRQ), \
		&IRQ_CONTROL(unit ## _CC6_IRQ), \
	}, \
}

const struct capcom CAPCOMS[2] = {
	CAPCOM_UNIT(CAPCOM1),
	CAPCOM_UNIT(CAPCOM2),
};

void capcom_reset(const struct capcom *capcom) {
	*capcom->timer_control = 0;
	*capcom->modes[0] = 0;
	*capcom->modes[1] = 0;
	*capcom->double_register = 0;
	*capcom->single_event_mode = 0;
	*capcom->single_event_enable = 0;
	*capcom->output = 0;
	for (uint16_t timer = 0; timer < CAPCOM_TIMERS; timer++) {
		*capcom->timers[timer] = 0;
		*capcom->reloads[timer] = 0;
		*capcom->timer_irqs[timer] = 0;
	}
	for (uint16_t channel = 0; channel < CAPCOM_CHANNELS; channel++)
		capcom->channels[channel] = 0;
	for (uint16_t channel = 0; channel < CAPCOM_CHANNEL_IRQS; channel++)
		*capcom->channel_irqs[channel] = 0;
}

void capcom_set_mode(const struct capcom *capcom, uint16_t channel, uint16_t mode) {
	uint16_t shift = channel % CHANNELS_PER_REGISTER * MODE_BITS;
	volatile uint16_t __sfr *modes = capcom->modes[channel / CHANNELS_PER_REGISTER];
	*modes = (*modes & ~(0xF << shift)) | (mode << shift);
}
