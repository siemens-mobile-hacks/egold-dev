#pragma once

#include <stdbool.h>
#include <stdint.h>

// The SSC is a master whose transmitter and receiver are joined inside the module. The pins stay GPIOs.
void ssc_loopback_start(uint16_t control, uint16_t reload);
void ssc_loopback_stop(void);
bool ssc_wait_received(uint16_t *received);
bool ssc_loopback_transfer(uint16_t value, uint16_t *received);
