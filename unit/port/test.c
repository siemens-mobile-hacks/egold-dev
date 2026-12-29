#include "gpio.h"
#include "printf.h"
#include "test.h"

#define BIT_US 9
// '@' starts with the start bit and six zero bits.
#define LOW_BITS 7
#define TX_MASK BIT(GPIO_P7_4 & 0xF)
// P6.12-P6.14 have the function 1 after the reset, P6.12 and P6.13 are the pins of the I2C.
#define P6ALT0_RESET_VALUE 0x7000

static uint32_t measure_tx_low_us(void) {
	stopwatch_t start = stopwatch_get();
	ASC0_TXB = '@';
	while (gpio_get(GPIO_P7_4) && stopwatch_elapsed_us(start) < 1000)
		;
	start = stopwatch_get();
	while (!gpio_get(GPIO_P7_4) && stopwatch_elapsed_us(start) < 1000)
		;
	uint32_t low_us = stopwatch_elapsed_us(start);
	test_delay_us(500);
	return low_us;
}

// Drives the TX pin as a port: high, low, high. The low pulse is far shorter than a start bit.
// The external watchdog pin does not suit: the phone turns off after fast edges.
static uint16_t read_output_levels(void) {
	uint16_t saved_direction = PORT_DP7;
	test_delay_us(500);
	PORT_P7 |= TX_MASK;
	PORT_DP7 |= TX_MASK;
	PORT_P7ALT0 &= ~TX_MASK;
	uint16_t first = PORT_P7;
	PORT_P7 &= ~TX_MASK;
	uint16_t second = PORT_P7;
	PORT_P7 |= TX_MASK;
	uint16_t third = PORT_P7;
	PORT_P7ALT0 |= TX_MASK;
	PORT_DP7 = saved_direction;
	return ((first & TX_MASK) != 0) << 2 | ((second & TX_MASK) != 0) << 1 | ((third & TX_MASK) != 0);
}

// The ASC0 keeps the TX pin high while the data latch is low.
static bool read_with_low_latch(bool is_output) {
	uint16_t saved_direction = PORT_DP7;
	uint16_t saved_data = PORT_P7;
	test_delay_us(500);
	if (is_output) {
		PORT_DP7 |= TX_MASK;
	} else {
		PORT_DP7 &= ~TX_MASK;
	}
	PORT_P7 = saved_data & ~TX_MASK;
	bool is_high = gpio_get(GPIO_P7_4);
	PORT_P7 = saved_data;
	PORT_DP7 = saved_direction;
	return is_high;
}

// The pins of P3 are inputs after the start. As outputs they only get the levels that they already have.
static void test_p3(void) {
	test_category("P3");
	uint16_t pins = PORT_P3;
	PORT_P3 = ~pins;
	uint16_t inputs = PORT_P3;
	PORT_P3 = pins;
	uint16_t saved_direction = PORT_DP3;
	PORT_DP3 = 0xFFFF;
	uint16_t outputs = PORT_P3;
	PORT_DP3 = saved_direction;
	test_eq_u32("the latch does not change the level of an input", pins, inputs);
	test_eq_u32("an output has the level of the latch", pins, outputs);
}

int main(void) {
	test_start("Ports");
	test_category("Reset");
	test_eq_u32("the pins of the I2C start with their module function", P6ALT0_RESET_VALUE, PORT_P6ALT0);

	test_category("Output");
	uint16_t levels = read_output_levels();
	test_eq_u32("the data register sets the level of an output", 0x5, levels);

	test_check("the port reads the latch of an output", !read_with_low_latch(true));
	test_check("the port reads the pin of an input", read_with_low_latch(false));

	test_category("Input");
	test_check("the idle RX pin is high", gpio_get(GPIO_P7_3));

	test_category("Alternate function");
	printf("# ");
	test_delay_us(500);
	bool is_idle_high = gpio_get(GPIO_P7_4);
	uint32_t low_us = measure_tx_low_us();
	printf("\n# TX was low for %lu us\n", low_us);
	test_check("the idle TX pin is high", is_idle_high);
	test_check("the port reads the level that the ASC0 drives",
		test_in_range(low_us, LOW_BITS * BIT_US * 85 / 100, LOW_BITS * BIT_US * 115 / 100));
	test_p3();
	return test_finish();
}
