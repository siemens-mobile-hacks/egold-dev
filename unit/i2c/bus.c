#include "i2c/bus.h"
#include "test.h"

#define WINDOW 3
#define WINDOW_512_BYTES 1
#define PIN_MASK (I2C_SCL_MASK | I2C_SDA_MASK)
#define FLAGS (I2C_STAT_DONE | I2C_STAT_RXRDY | I2C_STAT_ERROR)

void i2c_open_window(void) {
	XBUS_XADRS1_(WINDOW) = (((I2C_TXBUF_BASE & 0xFF00) >> 8) << XBUS_XADRS1__RGSAD_SHIFT) | WINDOW_512_BYTES;
	XBUS_XBCON1_(WINDOW) |= XBUS_XBCON1__BUSACT | XBUS_XBCON1__BTYP_DEMUX_16BIT | XBUS_XBCON1__MCTC | XBUS_XBCON1__RDYEN;
}

void i2c_connect_pins(void) {
	PORT_DP6 &= ~PIN_MASK;
	PORT_P6ALT1 &= ~PIN_MASK;
	PORT_P6ALT0 |= PIN_MASK;
}

void i2c_disconnect_pins(void) {
	PORT_DP6 &= ~PIN_MASK;
	PORT_P6ALT0 &= ~PIN_MASK;
}

void i2c_configure(uint16_t control, uint16_t divider) {
	I2C_CON = I2C_CON_RESET;
	I2C_CON = control;
	I2C_DIV = divider - 1;
}

uint16_t i2c_wait(void) {
	if (!test_wait_for_flag(&I2C_STAT, FLAGS, STOPWATCH_MAX_MS))
		return I2C_STAT;
	stopwatch_t start = stopwatch_get();
	while ((I2C_STAT & I2C_STAT_BUSY) && stopwatch_elapsed_us(start) < 1000)
		;
	return I2C_STAT;
}

void i2c_start(uint16_t count) {
	I2C_STAT = 0;
	I2C_LEN = count - 1;
	I2C_STAT = I2C_STAT_BUSY;
}

uint16_t i2c_read_register(uint16_t address, uint16_t reg) {
	I2C_TXBUF(0) = I2C_START | address;
	I2C_TXBUF(1) = reg;
	I2C_TXBUF(2) = I2C_START | address | I2C_READ;
	i2c_start(3);
	return i2c_wait();
}

uint16_t i2c_write_register(uint16_t address, uint16_t reg, uint16_t value) {
	I2C_TXBUF(0) = I2C_START | address;
	I2C_TXBUF(1) = reg;
	I2C_TXBUF(2) = value;
	i2c_start(3);
	return i2c_wait();
}
