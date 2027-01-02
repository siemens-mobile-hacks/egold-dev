#include "loopback.h"
#include "irq.h"
#include "test.h"

#define WORD_TIMEOUT_MS 20

void ssc_loopback_start(uint16_t control, uint16_t reload) {
	ssc_loopback_stop();
	SSC_BR = reload;
	SSC_CON = control | SSC_CON_LB | SSC_CON_MS_MASTER;
	SSC_CON |= SSC_CON_EN;
}

// The first write ends the transfer and clears the error flags, the second one clears the format.
void ssc_loopback_stop(void) {
	SSC_CON = 0;
	SSC_CON = 0;
	(void) SSC_RB;
	IRQ_CONTROL(SSC_TX_IRQ) = 0;
	IRQ_CONTROL(SSC_RX_IRQ) = 0;
	IRQ_CONTROL(SSC_ERR_IRQ) = 0;
}

bool ssc_wait_received(uint16_t *received) {
	if (!test_wait_for_flag(&IRQ_CONTROL(SSC_RX_IRQ), ITC_IC_IR, WORD_TIMEOUT_MS))
		return false;
	IRQ_CONTROL(SSC_RX_IRQ) = 0;
	*received = SSC_RB;
	return true;
}

bool ssc_loopback_transfer(uint16_t value, uint16_t *received) {
	SSC_TB = value;
	return ssc_wait_received(received);
}
