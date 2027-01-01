#include "i2c/bus.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define MODULE_ID 0xA300
#define CLOCKS_PER_US (CPU_OSC_FREQ / 1000000)
#define TOLERANCE_PERCENT 3

// The bus has one device, the D0950.
#define DEVICE (0x31 << 1)
#define NO_DEVICE (0x32 << 1)
#define DEVICE_ID_REGISTER 0
#define DIVIDER_100KHZ 64
#define SOFT_BIT_US 5
#define RUNNING_US 50

struct serial_case {
	const char *name;
	uint16_t control;
	uint16_t word;
	uint16_t bits;
};

struct interrupt_case {
	const char *name;
	uint16_t enable;
	bool on_write;
	bool on_read;
	bool on_error;
};

static const struct serial_case SERIAL_CASES[] = {
	{ "the data goes from bit 7 to bit 0", 0, 0x00C5, 0xC5 },
	{ "SHIFT_UP sends the bits 7-14", I2C_CON_SHIFT_UP, 0x6280, 0xA3 },
	{ "bit 3 with SHIFT_UP sends the low bit first", I2C_CON_UNK3 | I2C_CON_SHIFT_UP, 0x00C5, 0xA3 },
};

static const struct interrupt_case INTERRUPT_CASES[] = {
	{ "without an enable bit there is no request", 0, false, false, false },
	{ "DONE_IE raises a request at each end", I2C_CON_DONE_IE, true, true, true },
	{ "RXRDY_IE raises a request at a received byte", I2C_CON_RXRDY_IE, false, true, false },
	{ "ERROR_IE raises a request at a missing acknowledge", I2C_CON_ERROR_IE, false, false, true },
};

static uint16_t i2c_address(uint16_t address) {
	I2C_TXBUF(0) = I2C_START | address;
	i2c_start(1);
	return i2c_wait();
}

static void soft_line(uint16_t mask, bool high) {
	PORT_P6 &= ~mask;
	if (high)
		PORT_DP6 &= ~mask;
	else
		PORT_DP6 |= mask;
	test_delay_us(SOFT_BIT_US);
}

static bool soft_bit(bool value) {
	soft_line(I2C_SDA_MASK, value);
	soft_line(I2C_SCL_MASK, true);
	bool received = PORT_P6 & I2C_SDA_MASK;
	soft_line(I2C_SCL_MASK, false);
	return received;
}

static uint16_t soft_byte(uint16_t value, bool acknowledge) {
	uint16_t received = 0;
	for (uint16_t mask = 0x80; mask; mask >>= 1)
		received = (received << 1) | soft_bit(value & mask);
	soft_bit(!acknowledge);
	return received;
}

static void soft_start(void) {
	soft_line(I2C_SDA_MASK, true);
	soft_line(I2C_SCL_MASK, true);
	soft_line(I2C_SDA_MASK, false);
	soft_line(I2C_SCL_MASK, false);
}

static void soft_stop(void) {
	soft_line(I2C_SDA_MASK, false);
	soft_line(I2C_SCL_MASK, true);
	soft_line(I2C_SDA_MASK, true);
}

static uint16_t soft_read_register(uint16_t reg) {
	i2c_disconnect_pins();
	soft_start();
	soft_byte(DEVICE, false);
	soft_byte(reg, false);
	soft_start();
	soft_byte(DEVICE | I2C_READ, false);
	uint16_t value = soft_byte(0xFF, false);
	soft_stop();
	i2c_connect_pins();
	return value;
}

static void test_transfers(void) {
	test_category("Transfers with the device");
	PORT_PADOD &= ~PORT_PADOD_SDA;
	i2c_configure(I2C_BYTE_MODE, I2C_DIVIDER_361KHZ);
	test_eq_u32("the push-pull output hides the acknowledge", I2C_STAT_DONE | I2C_STAT_ERROR, i2c_address(DEVICE));
	PORT_PADOD |= PORT_PADOD_SDA;
	test_eq_u32("the open-drain output lets the device acknowledge", I2C_STAT_DONE, i2c_address(DEVICE));
	test_eq_u32("an address without a device sets ERROR", I2C_STAT_DONE | I2C_STAT_ERROR, i2c_address(NO_DEVICE));

	uint16_t expected = soft_read_register(DEVICE_ID_REGISTER);
	printf("# the software I2C reads %02X\n", expected);
	test_check("the software I2C reads data", expected != 0 && expected != 0xFF);
	uint16_t read_status = i2c_read_register(DEVICE, DEVICE_ID_REGISTER);
	test_eq_u32("a read ends with RXRDY and DONE", I2C_STAT_DONE | I2C_STAT_RXRDY, read_status);
	test_eq_u32("the received byte is the byte of the software I2C", expected, I2C_RXB);
	i2c_configure(I2C_BYTE_MODE, DIVIDER_100KHZ);
	i2c_read_register(DEVICE, DEVICE_ID_REGISTER);
	test_eq_u32("the byte is the same at the lowest clock", expected, I2C_RXB);
}

static bool raises_request(void) {
	test_settle();
	bool request = IRQ_CONTROL(I2C_IRQ) & ITC_IC_IR;
	IRQ_CONTROL(I2C_IRQ) = 0;
	return request;
}

static void test_interrupts(void) {
	test_category("Interrupts");
	for (uint16_t i = 0; i < ARRAY_SIZE(INTERRUPT_CASES); i++) {
		const struct interrupt_case *item = &INTERRUPT_CASES[i];
		i2c_configure(I2C_BYTE_MODE | item->enable, I2C_DIVIDER_361KHZ);
		IRQ_CONTROL(I2C_IRQ) = 0;
		i2c_address(DEVICE);
		bool on_write = raises_request();
		i2c_read_register(DEVICE, DEVICE_ID_REGISTER);
		bool on_read = raises_request();
		i2c_address(NO_DEVICE);
		bool on_error = raises_request();
		printf("# %X: write %u, read %u, error %u\n", item->enable, on_write, on_read, on_error);
		test_check(item->name, on_write == item->on_write && on_read == item->on_read && on_error == item->on_error);
	}

	i2c_configure(I2C_BYTE_MODE, I2C_DIVIDER_361KHZ);
	i2c_address(DEVICE);
	I2C_CON |= I2C_CON_DONE_IE;
	test_check("an enable bit for a set flag raises a request", raises_request());
	I2C_STAT = 0;
	I2C_STAT = I2C_STAT_DONE;
	test_check("a flag from the software raises a request", raises_request());
}

// The serial mode has no acknowledge, and the device ignores it because no start condition occurs.
static uint32_t measure_serial_us(uint16_t bits, uint16_t divider, uint16_t count) {
	i2c_configure(I2C_CON_SERIAL | I2C_DATA_BITS(bits), divider);
	for (uint16_t i = 0; i < count; i++)
		I2C_TXBUF(i) = 0;
	stopwatch_t start = stopwatch_get();
	i2c_start(count);
	i2c_wait();
	return stopwatch_elapsed_us(start);
}

static void check_serial_time(const char *name, uint16_t bits, uint16_t divider, uint16_t count) {
	uint32_t expected = 4UL * divider * bits * count / CLOCKS_PER_US;
	uint32_t time = measure_serial_us(bits, divider, count);
	uint32_t tolerance = expected * TOLERANCE_PERCENT / 100;
	printf("# %u words of %u bits, divider %u: %lu us, expected %lu us\n", count, bits, divider, time, expected);
	test_check(name, test_in_range(time, expected - tolerance, expected + tolerance));
}

static void test_clock(void) {
	test_category("Clock and length");
	check_serial_time("a bit takes 4 input clocks for each step of the divider", 8, 64, 64);
	check_serial_time("the half divider halves the time", 8, 32, 64);
	check_serial_time("BITS sets the length of a word", 16, 32, 64);
	check_serial_time("LEN sets the number of the words", 16, 64, 16);

	// T6 runs from the same module clock, so the time does not change for it.
	uint16_t saved = CGU_CORE_CLK;
	uint32_t base = measure_serial_us(16, 64, 16);
	CGU_CORE_CLK = saved & ~CGU_CORE_CLK_MODULE_CLK;
	uint32_t time = measure_serial_us(16, 64, 16);
	CGU_CORE_CLK = saved;
	test_delay_us(1000);
	test_check("the module clock drives the I2C", test_in_range(time, base - base / 50, base + base / 50));
}

static uint16_t capture_serial(const struct serial_case *item) {
	i2c_configure(I2C_CON_SERIAL | I2C_BYTE_MODE | item->control, DIVIDER_100KHZ);
	I2C_TXBUF(0) = item->word;
	i2c_start(1);
	uint16_t bits = 0, count = 0;
	bool last = true;
	stopwatch_t start = stopwatch_get();
	while (count < 8 && stopwatch_elapsed_us(start) < 1000) {
		uint16_t pins = PORT_P6;
		bool high = pins & I2C_SCL_MASK;
		if (high && !last) {
			bits = (bits << 1) | ((pins & I2C_SDA_MASK) != 0);
			count++;
		}
		last = high;
	}
	i2c_wait();
	return count == 8 ? bits : 0xFFFF;
}

static void test_serial_data(void) {
	test_category("Data of the serial mode");
	for (uint16_t i = 0; i < ARRAY_SIZE(SERIAL_CASES); i++)
		test_eq_u32(SERIAL_CASES[i].name, SERIAL_CASES[i].bits, capture_serial(&SERIAL_CASES[i]));
}

static void test_stop(void) {
	test_category("Stop of a transfer");
	i2c_configure(I2C_CON_SERIAL | I2C_BYTE_MODE, DIVIDER_100KHZ);
	i2c_start(8);
	test_delay_us(RUNNING_US);
	I2C_STAT = 0;
	test_check("a cleared BUSY does not stop a running transfer", test_wait_for_flag(&I2C_STAT, I2C_STAT_DONE, 10));

	i2c_configure(I2C_CON_SERIAL | I2C_BYTE_MODE, DIVIDER_100KHZ);
	i2c_start(8);
	test_delay_us(RUNNING_US);
	I2C_CON |= I2C_CON_RESET;
	test_eq_u32("RESET clears the status", 0, I2C_STAT);
	test_eq_u32("RESET keeps the length", 7, I2C_LEN);
	I2C_CON &= ~I2C_CON_RESET;
	test_check("the transfer does not continue after RESET", !test_wait_for_flag(&I2C_STAT, I2C_STAT_DONE, 10));
}

int main(void) {
	test_start("I2C");
	i2c_open_window();
	test_eq_u32("module ID", MODULE_ID, I2C_ID);
	uint16_t saved_pads = PORT_PADOD;
	i2c_connect_pins();

	test_transfers();
	test_interrupts();
	test_clock();
	test_serial_data();
	test_stop();

	I2C_CON = I2C_CON_RESET;
	i2c_disconnect_pins();
	PORT_PADOD = saved_pads;
	return test_finish();
}
