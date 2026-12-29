#include <pmic/D0950.h>

#include "gpio.h"
#include "i2c/bus.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define DEVICE (D0950_I2C_ADDR << 1)
#define HOST_LINE_SETTLE_MS 100
#define CHARGER D0950_IRQ_STATUS_1_CHARGER
#define ONLY_CHARGER (D0950_IRQ_MASK_1_VALUE & ~CHARGER)
#define MEASURED D0950_IRQ_STATUS_1_CHARGE_MEASURED
#define ONLY_MEASURED (D0950_IRQ_MASK_1_VALUE & ~MEASURED)
#define USB_PRESENT D0950_IRQ_STATUS_2_USB_PRESENT
#define ONLY_USB_PRESENT (D0950_IRQ_MASK_2_VALUE & ~USB_PRESENT)
#define SUPPLY_FALL_US 100000
#define MEASUREMENT_MIN_US 148000
#define MEASUREMENT_MAX_US 180000
#define MEASUREMENT_POLL_US 100

struct edge_case {
	const char *name;
	uint16_t edge;
	uint16_t mask;
	bool request_on_event;
	bool request_on_status_read;
};

static const struct edge_case EDGE_CASES[] = {
	{ "Rising TWI_INT", SCU_EXICON_EXI6ES_RISING_EDGE, ONLY_CHARGER, true, false },
	{ "Falling TWI_INT", SCU_EXICON_EXI6ES_FALLING_EDGE, ONLY_CHARGER, false, true },
	{ "Masked charger event", SCU_EXICON_EXI6ES_BOTH_EDGES, D0950_IRQ_MASK_1_VALUE, false, false },
};

static bool connected_dtr;

static uint16_t read_reg(uint16_t reg) {
	test_check_invariant("PMIC register read", !(i2c_read_register(DEVICE, reg) & I2C_STAT_ERROR));
	return I2C_RXB;
}

static void write_reg(uint16_t reg, uint16_t value) {
	test_check_invariant("PMIC register write", !(i2c_write_register(DEVICE, reg, value) & I2C_STAT_ERROR));
}

static bool take_request(void) {
	test_settle();
	bool request = IRQ_CONTROL(SCU_FEX6_IRQ) & ITC_IC_IR;
	IRQ_CONTROL(SCU_FEX6_IRQ) = 0;
	return request;
}

static void set_dtr(bool active) {
	(void) ASC0_RXB;
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	printf("# HOST-CMD: DTR %u; WAIT %u; SEND 21\n", active, HOST_LINE_SETTLE_MS);
	bool is_done = false;
	for (uint16_t i = 0; i < 10 && !is_done; i++)
		is_done = test_wait_for_flag(&IRQ_CONTROL(ASC0_RX_IRQ), ITC_IC_IR, HOST_LINE_SETTLE_MS);
	test_check_invariant("the host sets DTR", is_done && ASC0_RXB == '!');
}

static void set_charger(bool connected) {
	set_dtr(connected == connected_dtr);
}

static void start_without_charger(uint16_t edge) {
	SCU_EXICON = 0;
	write_reg(D0950_IRQ_MASK_1, ONLY_CHARGER);
	set_charger(false);
	read_reg(D0950_IRQ_STATUS_1);
	read_reg(D0950_IRQ_STATUS_1);
	test_check("TWI_INT is low", !gpio_get(GPIO_I2C_IRQ));
	SCU_EXICON = edge;
	take_request();
}

// Needs a D0950 that has just got its supply, and no earlier read of IRQ_STATUS_2.
static void test_power_on(void) {
	test_category("First events after power-on");
	write_reg(D0950_IRQ_MASK_1, ONLY_CHARGER);
	set_charger(true);
	test_check("no TWI_INT before the first read of IRQ_STATUS_2", !gpio_get(GPIO_I2C_IRQ));
	test_eq_u32("IRQ_STATUS_1 reports the charger", CHARGER, read_reg(D0950_IRQ_STATUS_1));
	read_reg(D0950_IRQ_STATUS_2);
	set_charger(false);
	test_check("TWI_INT after both registers were read", gpio_get(GPIO_I2C_IRQ));
}

static void test_charger_event(const struct edge_case *item, bool connected) {
	set_charger(connected);
	test_eq_u32("request on the event", item->request_on_event, take_request());
	uint16_t status = read_reg(D0950_IRQ_STATUS_1);
	test_eq_u32("request on the status read", item->request_on_status_read, take_request());
	if (connected) {
		test_eq_u32("the charger is connected", CHARGER, status);
	} else {
		test_eq_u32("the charger is disconnected", 0, status);
	}
}

static void test_edges(void) {
	for (uint16_t i = 0; i < ARRAY_SIZE(EDGE_CASES); i++) {
		test_category(EDGE_CASES[i].name);
		start_without_charger(EDGE_CASES[i].edge);
		write_reg(D0950_IRQ_MASK_1, EDGE_CASES[i].mask);
		test_charger_event(&EDGE_CASES[i], true);
		test_charger_event(&EDGE_CASES[i], false);
	}
}

static void test_acknowledge(void) {
	test_category("Status read that acknowledges the charger");
	start_without_charger(0);
	set_charger(true);
	read_reg(D0950_IRQ_STATUS_2);
	test_check("IRQ_STATUS_2 leaves TWI_INT high", gpio_get(GPIO_I2C_IRQ));
	read_reg(D0950_IRQ_STATUS_1);
	test_check("IRQ_STATUS_1 lowers TWI_INT", !gpio_get(GPIO_I2C_IRQ));
}

static void test_second_event(void) {
	test_category("Second event before the status read");
	start_without_charger(0);
	set_charger(true);
	set_charger(false);
	test_eq_u32("the first read returns the first state", CHARGER, read_reg(D0950_IRQ_STATUS_1));
	test_check("TWI_INT is high after the first read", gpio_get(GPIO_I2C_IRQ));
	test_eq_u32("the second read returns the current state", 0, read_reg(D0950_IRQ_STATUS_1));
	test_check("the second read lowers TWI_INT", !gpio_get(GPIO_I2C_IRQ));

	test_category("State restored before the status read");
	set_charger(true);
	set_charger(false);
	set_charger(true);
	test_eq_u32("the read returns the restored state", CHARGER, read_reg(D0950_IRQ_STATUS_1));
	test_check("the read lowers TWI_INT", !gpio_get(GPIO_I2C_IRQ));
}

static void test_mask_of_pending_event(void) {
	test_category("Mask of a pending event");
	start_without_charger(0);
	set_charger(true);
	test_check("the event raises TWI_INT", gpio_get(GPIO_I2C_IRQ));
	write_reg(D0950_IRQ_MASK_1, D0950_IRQ_MASK_1_VALUE);
	test_check("the mask lowers TWI_INT", !gpio_get(GPIO_I2C_IRQ));
	write_reg(D0950_IRQ_MASK_1, ONLY_CHARGER);
	test_check("a cleared mask does not raise TWI_INT", !gpio_get(GPIO_I2C_IRQ));
}

// The falling supply of the removed charger passes the voltage range of USB for less than SUPPLY_FALL_US.
static void remove_charger(uint16_t mask) {
	write_reg(D0950_IRQ_MASK_1, D0950_IRQ_MASK_1_VALUE);
	write_reg(D0950_IRQ_MASK_2, D0950_IRQ_MASK_2_VALUE);
	set_charger(false);
	set_charger(true);
	read_reg(D0950_IRQ_STATUS_2);
	read_reg(D0950_IRQ_STATUS_2);
	write_reg(D0950_IRQ_MASK_2, mask);
	set_charger(false);
	test_delay_us(SUPPLY_FALL_US);
}

static void test_usb_event(void) {
	test_category("USB_PRESENT while the supply falls");
	remove_charger(ONLY_USB_PRESENT);
	read_reg(D0950_IRQ_STATUS_1);
	test_check("IRQ_STATUS_1 leaves TWI_INT high", gpio_get(GPIO_I2C_IRQ));
	test_eq_u32("the first read returns USB_PRESENT", USB_PRESENT, read_reg(D0950_IRQ_STATUS_2));
	test_check("TWI_INT is high after the first read", gpio_get(GPIO_I2C_IRQ));
	test_eq_u32("the second read returns the current state", 0, read_reg(D0950_IRQ_STATUS_2));
	test_check("the second read lowers TWI_INT", !gpio_get(GPIO_I2C_IRQ));

	test_category("Masked USB_PRESENT");
	remove_charger(D0950_IRQ_MASK_2_VALUE);
	test_check("TWI_INT stays low", !gpio_get(GPIO_I2C_IRQ));
	test_eq_u32("the status is not latched", 0, read_reg(D0950_IRQ_STATUS_2));
	write_reg(D0950_IRQ_MASK_2, D0950_IRQ_MASK_2_VALUE);
}

static uint32_t measure_charge_current(uint16_t mask) {
	write_reg(D0950_IRQ_MASK_1, mask);
	read_reg(D0950_IRQ_STATUS_1);
	read_reg(D0950_IRQ_STATUS_1);
	write_reg(D0950_CHARGE_STATUS, D0950_CHARGE_STATUS_START);
	uint32_t elapsed_us = 0;
	stopwatch_t start = stopwatch_get();
	while ((read_reg(D0950_CHARGE_STATUS) & D0950_CHARGE_STATUS_START) && elapsed_us < MEASUREMENT_MAX_US) {
		test_delay_us(MEASUREMENT_POLL_US);
		stopwatch_t now = stopwatch_get();
		elapsed_us += (uint32_t) (stopwatch_t) (now - start) * STOPWATCH_DIVIDER / (CPU_OSC_FREQ / 1000000);
		start = now;
	}
	test_delay_us(1000);
	return elapsed_us;
}

static void test_charge_measurement(void) {
	test_category("Measurement of the charge current without a charger");
	set_charger(false);
	uint32_t elapsed_us = measure_charge_current(ONLY_MEASURED);
	test_check("the time of the measurement", test_in_range(elapsed_us, MEASUREMENT_MIN_US, MEASUREMENT_MAX_US));
	test_check("the end raises TWI_INT", gpio_get(GPIO_I2C_IRQ));
	test_eq_u32("the result is zero", 0, read_reg(D0950_CHARGE_STATUS));
	test_eq_u32("the first read returns CHARGE_MEASURED", MEASURED, read_reg(D0950_IRQ_STATUS_1));
	test_check("the read lowers TWI_INT", !gpio_get(GPIO_I2C_IRQ));
	test_eq_u32("the read clears CHARGE_MEASURED", 0, read_reg(D0950_IRQ_STATUS_1));

	test_category("Masked CHARGE_MEASURED");
	measure_charge_current(D0950_IRQ_MASK_1_VALUE);
	test_check("TWI_INT stays low", !gpio_get(GPIO_I2C_IRQ));
	test_eq_u32("the status still returns CHARGE_MEASURED", MEASURED, read_reg(D0950_IRQ_STATUS_1));
}

int main(void) {
	test_start("D0950 interrupts");
	i2c_open_window();
	i2c_connect_pins();
	uint16_t saved_pads = PORT_PADOD;
	PORT_PADOD |= PORT_PADOD_SDA;
	i2c_configure(I2C_BYTE_MODE, I2C_DIVIDER_361KHZ);
	SCU_EXISEL = SCU_EXISEL_EXI6SS_A;
	write_reg(D0950_IRQ_MASK_1, D0950_IRQ_MASK_1_VALUE);
	write_reg(D0950_IRQ_MASK_2, D0950_IRQ_MASK_2_VALUE);

	// A cable that pumps its voltage up with DTR supplies the charger input when DTR goes low, and only for 0.9 s.
	set_dtr(true);
	connected_dtr = read_reg(D0950_IRQ_STATUS_1) & CHARGER;

	test_power_on();
	test_edges();
	test_acknowledge();
	test_second_event();
	test_mask_of_pending_event();
	test_usb_event();
	test_charge_measurement();

	set_dtr(false);
	SCU_EXICON = 0;
	IRQ_CONTROL(SCU_FEX6_IRQ) = 0;
	write_reg(D0950_IRQ_MASK_1, 0);
	write_reg(D0950_IRQ_MASK_2, 0);
	I2C_CON = I2C_CON_RESET;
	i2c_disconnect_pins();
	PORT_PADOD = saved_pads;
	return test_finish();
}
