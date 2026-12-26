#pragma once

#include <stdbool.h>
#include <stdint.h>

// Disconnects the ASC0 from the TX pin and joins its transmitter and receiver.
// Nothing may be printed until loopback_stop().
void loopback_start(uint16_t control, uint16_t reload, uint16_t divider);
void loopback_stop(void);
bool loopback_transfer(uint16_t value, uint16_t *received);
// The duration of characters without gaps between them. The first start bit waits for the baud rate timer,
// so one character alone has no exact length. Returns 0 after a timeout.
uint32_t loopback_measure_us(uint16_t characters);
