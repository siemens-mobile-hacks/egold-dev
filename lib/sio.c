#include <stdint.h>
#include "sio.h"

#define S0TBUF (*(volatile uint16_t __sfr *) 0xfeb0)
#define S0TIC (*(volatile uint16_t __sfr *) 0xff6c)
#define S0TIR (1u << 7)

void sio_putc(char ch) {
	S0TIC &= ~S0TIR;
	S0TBUF = (uint8_t) ch;
	while (!(S0TIC & S0TIR))
		;
}

void sio_puts(const char *text) {
	while (*text)
		sio_putc(*text++);
}
