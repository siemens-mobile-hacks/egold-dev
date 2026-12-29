#include "irq.h"
#include "printf.h"
#include "test.h"

#define STREAM_BYTES 4096
#define HOST_PAUSE_MS 20
#define SILENCE_US 100000
#define INVERTED_US 5000
#define LAST_CHARACTER_US 200
#define ERROR_FLAGS (ASC0_CON_PE | ASC0_CON_FE | ASC0_CON_OE)

struct receive_case {
	const char *name;
	const char *command;
	uint16_t control;
	uint16_t value;
	uint16_t errors;
};

// The host sends 8 data bits and a stop bit of 1, which the receiver takes for the parity bit.
static const struct receive_case RECEIVE_CASES[] = {
	{ "a character", "SEND 41", ASC0_CON_M_ASYNC_8BIT | ASC0_CON_FEN, 0x041, 0 },
	{ "wrong parity", "SEND 41", ASC0_CON_M_ASYNC_PARITY_8BIT | ASC0_CON_PEN, 0x141, ASC0_CON_PE },
	{ "right parity", "SEND 43", ASC0_CON_M_ASYNC_PARITY_8BIT | ASC0_CON_PEN, 0x143, 0 },
	{ "wrong parity without PEN", "SEND 41", ASC0_CON_M_ASYNC_PARITY_8BIT, 0x141, 0 },
	{ "break", "BREAK 20", ASC0_CON_M_ASYNC_8BIT | ASC0_CON_FEN, 0x000, ASC0_CON_FE },
	{ "break without FEN", "BREAK 20", ASC0_CON_M_ASYNC_8BIT, 0x000, 0 },
};

static volatile uint16_t received_count;
static volatile uint16_t error_count;
static volatile uint16_t mismatch_count;
static volatile uint16_t first_value;
static volatile uint16_t first_errors;

__attribute__((interrupt(ASC0_RX_IRQ))) static void handle_receive(void) {
	uint16_t errors = ASC0_CON & ERROR_FLAGS;
	uint16_t value = ASC0_RXB;
	if (!received_count) {
		first_value = value;
		first_errors = errors;
	}
	if ((uint8_t) value != (uint8_t) received_count)
		mismatch_count++;
	received_count++;
}

__attribute__((interrupt(ASC0_ERR_IRQ))) static void handle_error(void) {
	error_count++;
}

// The host answers after a pause, so the last printed character leaves with the old setup.
static uint16_t start_receiver(const char *command, uint16_t control) {
	printf("# HOST-CMD: WAIT %u\n# HOST-CMD: %s\n", HOST_PAUSE_MS, command);
	test_delay_us(LAST_CHARACTER_US);
	uint16_t saved = ASC0_CON;
	(void) ASC0_RXB;
	ASC0_CON = (saved & ~ASC0_CON_M) | control;
	received_count = 0;
	error_count = 0;
	mismatch_count = 0;
	IRQ_CONTROL(ASC0_RX_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	IRQ_CONTROL(ASC0_ERR_IRQ) = ITC_IC_IE | (6 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	return saved;
}

static void stop_receiver(uint16_t saved_control) {
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	IRQ_CONTROL(ASC0_ERR_IRQ) = 0;
	(void) ASC0_RXB;
	ASC0_CON = saved_control;
}

static void wait_for_silence(void) {
	uint16_t last_count = received_count;
	stopwatch_t last_change = stopwatch_get();
	while (stopwatch_elapsed_us(last_change) < SILENCE_US) {
		if (received_count != last_count) {
			last_count = received_count;
			last_change = stopwatch_get();
		}
		wdt_serve();
	}
}

static void test_stream(void) {
	test_category("Stream from the host");
	char command[32];
	snprintf(command, sizeof(command), "SEND_SEQUENCE %u", STREAM_BYTES);
	uint16_t saved = start_receiver(command, ASC0_CON_M_ASYNC_8BIT | ASC0_CON_FEN | ASC0_CON_OEN);
	wait_for_silence();
	uint16_t errors = ASC0_CON & ERROR_FLAGS;
	stop_receiver(saved);
	test_eq_u32("every character calls the receive interrupt", STREAM_BYTES, received_count);
	test_eq_u32("the characters keep their order", 0, mismatch_count);
	test_eq_u32("no error flags", 0, errors);
	test_eq_u32("no error interrupts", 0, error_count);
}

static void test_receive_case(const struct receive_case *receive) {
	// The serial line of QEMU carries only whole characters.
	if (test_is_qemu() && receive->value == 0) {
		test_skip(receive->name, "QEMU cannot send a break");
		return;
	}
	uint16_t saved = start_receiver(receive->command, receive->control);
	wait_for_silence();
	uint16_t errors = ASC0_CON & ERROR_FLAGS;
	ASC0_CON &= ~ERROR_FLAGS;
	uint16_t cleared = ASC0_CON & ERROR_FLAGS;
	stop_receiver(saved);
	test_category(receive->name);
	test_eq_u32("the receive interrupt comes once", 1, received_count);
	test_eq_u32("the value is received", receive->value, first_value);
	test_eq_u32("the error flags are set before the receive interrupt", receive->errors, first_errors);
	test_eq_u32("reading RXB keeps the error flags", receive->errors, errors);
	test_eq_u32("the software clears the error flags", 0, cleared);
	test_eq_u32("an error calls the error interrupt", receive->errors ? 1 : 0, error_count);
}

static void test_inverter(void) {
	uint16_t saved = start_receiver("SEND 41", ASC0_CON_M_ASYNC_8BIT | ASC0_CON_FEN);
	ASC0_ABCON = ASC0_ABCON_RXINV;
	test_delay_us(INVERTED_US);
	uint16_t count = received_count;
	uint16_t value = first_value;
	uint16_t errors = first_errors;
	ASC0_ABCON = 0;
	wait_for_silence();
	ASC0_CON &= ~ERROR_FLAGS;
	stop_receiver(saved);

	test_category("Receive inverter");
	test_eq_u32("the idle line becomes a break", 1, count);
	test_eq_u32("the break is received as 0", 0, value);
	test_eq_u32("the break has no stop bit", ASC0_CON_FE, errors);
}

int main(void) {
	test_start("Serial interface ASC0 with the host");
	irq_set_handler(ASC0_RX_IRQ, handle_receive);
	irq_set_handler(ASC0_ERR_IRQ, handle_error);
	test_stream();
	for (unsigned int index = 0; index < ARRAY_SIZE(RECEIVE_CASES); index++)
		test_receive_case(&RECEIVE_CASES[index]);
	test_inverter();
	return test_finish();
}
