#include <pmic/D0950.h>

#include "gpio.h"
#include "i2c/bus.h"
#include "printf.h"
#include "test.h"

#define DEVICE (D0950_I2C_ADDR << 1)
#define REGISTER_COUNT 0x20
#define POWER_KEY BIT(1)
#define KEY_TIMEOUT_MS 280000UL
#define DEBOUNCE_US 20000
// A cable with auto-ignition still supplies the charger input after the start.
#define CHARGER_FALL_MS 2000
#define SCAN_COUNT 100

static uint8_t idle_registers[REGISTER_COUNT];

static uint16_t read_reg(uint16_t reg) {
	test_check_invariant("PMIC register read", !(i2c_read_register(DEVICE, reg) & I2C_STAT_ERROR));
	return I2C_RXB;
}

static void write_reg(uint16_t reg, uint16_t value) {
	test_check_invariant("PMIC register write", !(i2c_write_register(DEVICE, reg, value) & I2C_STAT_ERROR));
}

static void delay_ms(uint16_t ms) {
	for (uint16_t i = 0; i < ms; i++) {
		test_delay_us(1000);
		test_watchdog_reset();
	}
}

static bool is_key_pressed(void) {
	return !(KEYPAD_KBDINP & POWER_KEY);
}

static bool wait_for_key(bool is_pressed) {
	for (uint32_t ms = 0; ms < KEY_TIMEOUT_MS; ms++) {
		if (is_key_pressed() == is_pressed) {
			test_delay_us(DEBOUNCE_US);
			return true;
		}
		delay_ms(1);
	}
	return false;
}

// The status registers hold an event until they are read, so the first scan also shows the events of the edge.
static void test_registers(void) {
	bool was_requested = false;
	uint16_t changes = 0;
	for (uint16_t scan = 0; scan < SCAN_COUNT; scan++) {
		was_requested |= gpio_get(GPIO_I2C_IRQ);
		for (uint16_t reg = 0; reg < REGISTER_COUNT; reg++) {
			uint8_t value = read_reg(reg);
			if (value != idle_registers[reg]) {
				printf("# register %02X: %02X, idle %02X\n", reg, value, idle_registers[reg]);
				changes++;
			}
		}
	}
	test_eq_u32("no register changes", 0, changes);
	test_check("TWI_INT stays low", !was_requested);
}

static void test_power_key(void) {
	test_category("Press");
	printf("# HOST-CMD: PRESS END_CALL\n");
	if (!test_check("KP7 sees the press", wait_for_key(true)))
		return;
	test_registers();

	test_category("Release");
	printf("# HOST-CMD: RELEASE END_CALL\n");
	if (test_check("KP7 sees the release", wait_for_key(false)))
		test_registers();
}

int main(void) {
	test_start("D0950 and the power key");
	i2c_open_window();
	i2c_connect_pins();
	uint16_t saved_pads = PORT_PADOD;
	PORT_PADOD |= PORT_PADOD_SDA;
	i2c_configure(I2C_BYTE_MODE, I2C_DIVIDER_361KHZ);
	PORT_PADIE |= PORT_PADIE_KP7;
	write_reg(D0950_IRQ_MASK_1, 0);
	write_reg(D0950_IRQ_MASK_2, 0);

	if (test_check("the key is released at the start", wait_for_key(false))) {
		delay_ms(CHARGER_FALL_MS);
		for (uint16_t pass = 0; pass < 2; pass++) {
			for (uint16_t reg = 0; reg < REGISTER_COUNT; reg++)
				idle_registers[reg] = read_reg(reg);
		}
		test_power_key();
	}

	I2C_CON = I2C_CON_RESET;
	i2c_disconnect_pins();
	PORT_PADOD = saved_pads;
	return test_finish();
}
