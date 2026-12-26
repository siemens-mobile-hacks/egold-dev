#include "sio.h"
#include "irq.h"

void sio_init(void) {
	ASC0_CON = 0;
	ASC0_BG = SIO_BG;
	ASC0_FDV = SIO_FDV;
	ASC0_CON = ASC0_CON_M_ASYNC_8BIT | ASC0_CON_REN | ASC0_CON_FDE | ASC0_CON_CON_R;
}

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
