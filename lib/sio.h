#pragma once

// 26 MHz / (16 * (12 + 1)) * 472 / 512 is 115234 baud.
#define SIO_BG 12
#define SIO_FDV 472

void sio_init(void);
void sio_putc(char ch);
void sio_puts(const char *text);
