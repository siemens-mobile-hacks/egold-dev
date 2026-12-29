#pragma once

#include "egold.h"

#define I2C_SCL_MASK BIT(12)
#define I2C_SDA_MASK BIT(13)
#define I2C_DATA_BITS(count) (((count) - 1) << I2C_CON_BITS_SHIFT)
#define I2C_BYTE_MODE I2C_DATA_BITS(8)
#define I2C_START BIT(8)
#define I2C_READ BIT(0)
#define I2C_DIVIDER_361KHZ 17

void i2c_open_window(void);
void i2c_connect_pins(void);
void i2c_disconnect_pins(void);
void i2c_configure(uint16_t control, uint16_t divider);
void i2c_start(uint16_t count);
// Returns the status at the end of the transfer.
uint16_t i2c_wait(void);
// The address is the first byte of a write transfer. The received byte is in I2C_RXB.
uint16_t i2c_read_register(uint16_t address, uint16_t reg);
uint16_t i2c_write_register(uint16_t address, uint16_t reg, uint16_t value);
