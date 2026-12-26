#include "sio.h"
#include "irq.h"

void sio_putc(char ch) {
	IRQ_CONTROL(ASC0_TX_IRQ) &= ~ITC_IC_IR;
	ASC0_TBUF = (uint8_t) ch;
	while (!(IRQ_CONTROL(ASC0_TX_IRQ) & ITC_IC_IR))
		;
}

void sio_puts(const char *text) {
	while (*text)
		sio_putc(*text++);
}
