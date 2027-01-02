#include "gpio.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define INPUT_COUNT 4
#define INPUT_PINS GENMASK(9, 6)
#define P3_10_PIN BIT(GPIO_P3_10 & 0xF)
#define PULLED_PINS (INPUT_PINS | P3_10_PIN)
#define OUTPUT_PINS GENMASK(5, 0)
#define INPUT_PIN(index) (BIT(GPIO_P3_6 & 0xF) << (index))
#define ENABLE_ALL (PORT_PADIE_KP6 | PORT_PADIE_KP7 | PORT_PADIE_KP8 | PORT_PADIE_KP9)
#define PULL_KEYS (PORT_PADPU_KP6 | PORT_PADPU_KP7 | PORT_PADPU_KP8 | PORT_PADPU_KP9)
#define ALL_HIGH 0xF
// KP7 is the line of the power key and has an external pull-up of 220 kOhm.
#define KP7_PIN BIT(GPIO_P3_7 & 0xF)
#define RISE_US 5000
#define POWER_KEY_TIMEOUT_MS 10000

static const uint16_t OUTPUT_LEVELS[] = { 0, 0x15, 0x2A, 0x3F };

// A pressed key connects a line to a low output. The port does the same with the pin of the line.
static void press(uint16_t pins) {
	PORT_DP3 |= pins;
	test_delay_us(100);
}

static void release(uint16_t pins) {
	PORT_DP3 &= ~pins;
	test_delay_us(RISE_US);
}

// Only a pull-up raises a line after the port has discharged it.
static uint16_t read_pulled_pins(uint16_t pulls) {
	PORT_PADPU = 0;
	press(PULLED_PINS);
	PORT_PADPU = pulls;
	release(PULLED_PINS);
	return PORT_P3 & PULLED_PINS;
}

// The key is still pressed when it has just turned on the phone.
static bool wait_for_power_key_release(void) {
	for (uint16_t ms = 0; ms < POWER_KEY_TIMEOUT_MS; ms++) {
		if (KEYPAD_KBDINP & BIT(1))
			return true;
		test_delay_us(1000);
	}
	return false;
}

static bool take_request(void) {
	test_settle();
	bool has_request = (IRQ_CONTROL(KEYPAD_IRQ) & ITC_IC_IR) != 0;
	IRQ_CONTROL(KEYPAD_IRQ) = 0;
	return has_request;
}

static bool press_requests(uint16_t pins) {
	press(pins);
	return take_request();
}

static bool release_requests(uint16_t pins) {
	release(pins);
	return take_request();
}

static void test_pulls_before_einit(void) {
	test_category("Pull-ups before EINIT");
	test_eq_u32("P3.10 has a pull-up without PADPU", KP7_PIN | P3_10_PIN, read_pulled_pins(0));
	test_eq_u32("PADPU does not turn on the pull-ups of the keypad", KP7_PIN | P3_10_PIN, read_pulled_pins(PULL_KEYS));
}

static void test_pulls(void) {
	test_category("Pull-ups after EINIT");
	test_eq_u32("no pull-ups with PADPU = 0", KP7_PIN, read_pulled_pins(0));
	test_eq_u32("KP6", KP7_PIN | INPUT_PIN(0), read_pulled_pins(PORT_PADPU_KP6));
	test_eq_u32("KP8", KP7_PIN | INPUT_PIN(2), read_pulled_pins(PORT_PADPU_KP8));
	test_eq_u32("KP9", KP7_PIN | INPUT_PIN(3), read_pulled_pins(PORT_PADPU_KP9));
	test_eq_u32("P3.10", KP7_PIN | P3_10_PIN, read_pulled_pins(PORT_PADPU_P3_10));
	test_eq_u32("all lines of the keypad", INPUT_PINS, read_pulled_pins(PULL_KEYS));
}

static void test_inputs(void) {
	test_category("Inputs");
	for (uint16_t index = 0; index < INPUT_COUNT; index++) {
		press(INPUT_PIN(index));
		uint16_t levels = KEYPAD_KBDINP;
		PORT_PADIE = ENABLE_ALL & ~(PORT_PADIE_KP6 << index);
		uint16_t disabled_levels = KEYPAD_KBDINP;
		uint16_t pins = PORT_P3 & INPUT_PINS;
		PORT_PADIE = ENABLE_ALL;
		release(INPUT_PIN(index));
		printf("# KP%u\n", 6 + index);
		test_eq_u32("a low line clears its bit", ALL_HIGH & ~BIT(index), levels);
		test_eq_u32("a disabled input is high", ALL_HIGH, disabled_levels);
		test_eq_u32("the port sees the low line", INPUT_PINS & ~INPUT_PIN(index), pins);
	}
}

static void test_outputs(void) {
	test_category("Outputs");
	uint16_t levels[ARRAY_SIZE(OUTPUT_LEVELS)];
	PORT_P3ALT0 |= OUTPUT_PINS;
	for (uint16_t index = 0; index < ARRAY_SIZE(OUTPUT_LEVELS); index++) {
		KEYPAD_KBDOUT = OUTPUT_LEVELS[index];
		test_settle();
		levels[index] = PORT_P3 & OUTPUT_PINS;
	}
	uint16_t read_back = KEYPAD_KBDOUT;
	KEYPAD_KBDOUT = 0;
	PORT_P3ALT0 &= ~OUTPUT_PINS;
	for (uint16_t index = 0; index < ARRAY_SIZE(OUTPUT_LEVELS); index++)
		test_eq_u32("KBDOUT sets KP0-KP5", OUTPUT_LEVELS[index], levels[index]);
	test_eq_u32("KBDOUT reads as zero", 0, read_back);
}

static void test_requests(void) {
	test_category("Interrupt requests");
	take_request();
	for (uint16_t index = 0; index < INPUT_COUNT; index++) {
		bool is_press_requested = press_requests(INPUT_PIN(index));
		bool is_release_requested = release_requests(INPUT_PIN(index));
		printf("# KP%u\n", 6 + index);
		test_check("a press requests", is_press_requested);
		test_check("a release requests", is_release_requested);
	}

	test_check("the first of two lines requests", press_requests(INPUT_PIN(0)));
	test_check("the second line does not request", !press_requests(INPUT_PIN(2)));
	test_check("the release of one line does not request", !release_requests(INPUT_PIN(0)));
	test_check("the release of the last line requests", release_requests(INPUT_PIN(2)));

	PORT_PADIE = 0;
	test_check("a disabled input does not request", !press_requests(INPUT_PIN(0)));
	PORT_PADIE = ENABLE_ALL;
	test_check("enabling an input with a low line requests", take_request());
	PORT_PADIE = 0;
	test_check("disabling it requests", take_request());
	release(INPUT_PIN(0));
}

int main(void) {
	test_start("Keypad");
	test_category("Reset");
	test_eq_u32("the disabled inputs are high", ALL_HIGH, KEYPAD_KBDINP);
	test_eq_u32("there is no request", 0, IRQ_CONTROL(KEYPAD_IRQ));
	PORT_PADIE = ENABLE_ALL;
	if (!test_check("the power key is released", wait_for_power_key_release()))
		return test_finish();

	PORT_P3 &= ~PULLED_PINS;
	test_pulls_before_einit();
	__asm__ volatile("einit");
	test_pulls();
	test_inputs();
	test_outputs();
	test_requests();
	return test_finish();
}
