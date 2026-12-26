#include "loopback.h"
#include "gpio.h"
#include "irq.h"
#include "sio.h"
#include "test.h"

#define LAST_CHARACTER_US 200
#define FRAME_TIMEOUT_MS 10
#define TX_PIN_MASK BIT(GPIO_P7_4 & 0xF)

void loopback_start(uint16_t control, uint16_t reload, uint16_t divider) {
	test_delay_us(LAST_CHARACTER_US);
	PORT_P7ALT0 &= ~TX_PIN_MASK;
	ASC0_CON = 0;
	ASC0_BG = reload;
	ASC0_FDV = divider;
	(void) ASC0_RBUF;
	IRQ_CONTROL(ASC0_TX_IRQ) = 0;
	IRQ_CONTROL(ASC0_TB_IRQ) = 0;
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	IRQ_CONTROL(ASC0_ERR_IRQ) = 0;
	ASC0_CON = control | ASC0_CON_LB | ASC0_CON_CON_R;
}

// With OEN a character that is unread at a new setup raises OE on the next one.
void loopback_stop(void) {
	test_delay_us(LAST_CHARACTER_US);
	(void) ASC0_RBUF;
	sio_init();
	PORT_P7ALT0 |= TX_PIN_MASK;
}

bool loopback_transfer(uint16_t value, uint16_t *received) {
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	ASC0_TBUF = value;
	if (!test_wait_for_flag(&IRQ_CONTROL(ASC0_RX_IRQ), ITC_IC_IR, FRAME_TIMEOUT_MS))
		return false;
	*received = ASC0_RBUF;
	return true;
}

uint32_t loopback_measure_us(uint16_t characters) {
	stopwatch_t start = stopwatch_get();
	for (uint16_t index = 0; index <= characters; index++) {
		if (index == 1)
			start = stopwatch_get();
		IRQ_CONTROL(ASC0_TX_IRQ) = 0;
		ASC0_TBUF = 0x55;
		if (!test_wait_for_flag(&IRQ_CONTROL(ASC0_TX_IRQ), ITC_IC_IR, FRAME_TIMEOUT_MS))
			return 0;
	}
	return stopwatch_elapsed_us(start);
}
