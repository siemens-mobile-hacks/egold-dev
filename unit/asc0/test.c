#include "asc0/loopback.h"
#include "irq.h"
#include "printf.h"
#include "test.h"

#define CHARACTERS 20
#define TOLERANCE_PERCENT 2
#define FRAME_CONTROL (ASC0_CON_M_ASYNC_8BIT | ASC0_CON_REN)
#define FRAME_RELOAD 27
#define FRAME_US 345
#define SYNC_RELOAD 55
#define IRDA_PULSE_WIDTH 42

struct frame_case {
	const char *name;
	uint16_t control;
	uint16_t bits;
	uint16_t sent;
	uint16_t received;
};

struct rate_case {
	const char *name;
	uint16_t control;
	uint16_t reload;
	uint16_t divider;
	uint16_t clocks_per_bit;
};

static const struct frame_case FRAME_CASES[] = {
	{ "8 bits", ASC0_CON_M_ASYNC_8BIT, 10, 0xA5, 0xA5 },
	{ "8 bits, 2 stop bits", ASC0_CON_M_ASYNC_8BIT | ASC0_CON_STP_TWO, 11, 0x5A, 0x5A },
	{ "9 bits", ASC0_CON_M_ASYNC_9BIT, 11, 0x1A5, 0x1A5 },
	{ "8 bits, even parity, parity bit 0", ASC0_CON_M_ASYNC_PARITY_8BIT, 11, 0x55, 0x055 },
	{ "8 bits, even parity, parity bit 1", ASC0_CON_M_ASYNC_PARITY_8BIT, 11, 0x15, 0x115 },
	{ "8 bits, odd parity, parity bit 1", ASC0_CON_M_ASYNC_PARITY_8BIT | ASC0_CON_ODD, 11, 0x55, 0x155 },
	{ "7 bits, even parity, parity bit 1", ASC0_CON_M_ASYNC_PARITY_7BIT, 10, 0x15, 0x95 },
};

static const struct rate_case RATE_CASES[] = {
	{ "reload 13", 0, 13, 0, 16 * 14 * 2 },
	{ "reload 27", 0, 27, 0, 16 * 28 * 2 },
	{ "divider by 3", ASC0_CON_BRS_DIV3, 13, 0, 16 * 14 * 3 },
	{ "fractional divider 256/512", ASC0_CON_FDE, 13, 256, 16 * 14 * 2 },
	{ "fractional divider 0 is 512/512", ASC0_CON_FDE, 27, 0, 16 * 28 },
};

static volatile uint16_t transmit_count;
static volatile uint16_t buffer_count;
static volatile uint16_t receive_count;
static volatile uint16_t error_count;

__attribute__((interrupt(ASC0_TX_IRQ))) static void handle_transmit(void) {
	transmit_count++;
}

__attribute__((interrupt(ASC0_TB_IRQ))) static void handle_buffer(void) {
	buffer_count++;
}

__attribute__((interrupt(ASC0_RX_IRQ))) static void handle_receive(void) {
	receive_count++;
}

__attribute__((interrupt(ASC0_ERR_IRQ))) static void handle_error(void) {
	error_count++;
}

static bool is_close(uint32_t actual, uint32_t expected) {
	uint32_t tolerance = expected * TOLERANCE_PERCENT / 100;
	return test_in_range(actual, expected - tolerance, expected + tolerance);
}

static uint32_t characters_to_us(uint32_t bits, uint32_t clocks_per_bit) {
	return CHARACTERS * bits * clocks_per_bit / (CPU_OSC_FREQ / 1000000);
}

static void test_frames(void) {
	for (unsigned int index = 0; index < ARRAY_SIZE(FRAME_CASES); index++) {
		const struct frame_case *frame = &FRAME_CASES[index];
		uint16_t received = 0xFFFF;
		loopback_start(frame->control | ASC0_CON_REN | ASC0_CON_PEN | ASC0_CON_FEN | ASC0_CON_OEN, FRAME_RELOAD, 0);
		loopback_transfer(frame->sent, &received);
		uint16_t errors = ASC0_CON & (ASC0_CON_PE | ASC0_CON_FE | ASC0_CON_OE);
		uint32_t duration_us = loopback_measure_us(CHARACTERS);
		loopback_stop();

		uint32_t expected_us = characters_to_us(frame->bits, 16 * (FRAME_RELOAD + 1) * 2);
		test_category(frame->name);
		printf("# %u characters: %lu us, expected %lu us\n", CHARACTERS, duration_us, expected_us);
		test_eq_u32("the value is received", frame->received, received);
		test_check("the frame has the expected length", is_close(duration_us, expected_us));
		test_eq_u32("no error flags", 0, errors);
	}
}

static void test_rates(void) {
	test_category("Baud rate");
	for (unsigned int index = 0; index < ARRAY_SIZE(RATE_CASES); index++) {
		const struct rate_case *rate = &RATE_CASES[index];
		loopback_start(FRAME_CONTROL | rate->control, rate->reload, rate->divider);
		uint32_t duration_us = loopback_measure_us(CHARACTERS);
		loopback_stop();

		uint32_t expected_us = characters_to_us(10, rate->clocks_per_bit);
		printf("# %u characters: %lu us, expected %lu us\n", CHARACTERS, duration_us, expected_us);
		test_check(rate->name, is_close(duration_us, expected_us));
	}
}

static uint32_t wait_for_request_us(volatile uint16_t __sfr *control, stopwatch_t start) {
	test_wait_for_flag(control, ITC_IC_IR, 10);
	return stopwatch_elapsed_us(start);
}

static void test_request_times(void) {
	loopback_start(FRAME_CONTROL, FRAME_RELOAD, 0);
	stopwatch_t start = stopwatch_get();
	ASC0_TBUF = 0x55;
	uint32_t buffer_us = wait_for_request_us(&IRQ_CONTROL(ASC0_TB_IRQ), start);
	uint32_t transmit_us = wait_for_request_us(&IRQ_CONTROL(ASC0_TX_IRQ), start);
	uint32_t receive_us = wait_for_request_us(&IRQ_CONTROL(ASC0_RX_IRQ), start);
	loopback_stop();

	test_category("Request times");
	printf("# buffer empty %lu us, transmitted %lu us, received %lu us of a frame of %u us\n", buffer_us, transmit_us,
		receive_us, FRAME_US);
	test_check("the buffer is empty at the start of the frame", buffer_us < FRAME_US / 10);
	test_check("the transmit request comes in the last bits", test_in_range(transmit_us, FRAME_US * 9 / 10, FRAME_US));
	test_check("the receive request comes after the transmit request", receive_us > transmit_us);
	test_check("the receive request comes near the end of the frame", receive_us < FRAME_US * 11 / 10);
}

static void enable_request(volatile uint16_t __sfr *control, uint16_t group) {
	*control = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT) | (group << ITC_IC_GLVL_SHIFT);
}

static void test_interrupts(void) {
	loopback_start(FRAME_CONTROL | ASC0_CON_OEN, FRAME_RELOAD, 0);
	enable_request(&IRQ_CONTROL(ASC0_TX_IRQ), 0);
	enable_request(&IRQ_CONTROL(ASC0_TB_IRQ), 1);
	enable_request(&IRQ_CONTROL(ASC0_RX_IRQ), 2);
	enable_request(&IRQ_CONTROL(ASC0_ERR_IRQ), 3);
	CORE_PSW |= CORE_PSW_IEN;
	ASC0_TBUF = 0x11;
	test_delay_us(2 * FRAME_US);
	uint16_t counts[] = { transmit_count, buffer_count, receive_count, error_count };

	ASC0_TBUF = 0x22;
	test_delay_us(2 * FRAME_US);
	bool has_overrun = (ASC0_CON & ASC0_CON_OE) != 0;
	uint16_t overrun_errors = error_count;
	uint16_t overrun_value = ASC0_RBUF;
	CORE_PSW &= ~CORE_PSW_IEN;
	loopback_stop();
	IRQ_CONTROL(ASC0_TX_IRQ) = 0;
	IRQ_CONTROL(ASC0_TB_IRQ) = 0;
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	IRQ_CONTROL(ASC0_ERR_IRQ) = 0;

	test_category("Interrupts");
	test_eq_u32("transmit vector", 1, counts[0]);
	test_eq_u32("transmit buffer vector", 1, counts[1]);
	test_eq_u32("receive vector", 1, counts[2]);
	test_eq_u32("no error vector", 0, counts[3]);
	test_check("an unread character raises the overrun flag", has_overrun);
	test_eq_u32("the overrun calls the error vector", 1, overrun_errors);
	test_eq_u32("the last character replaces the unread one", 0x22, overrun_value);
}

static void test_disabled(void) {
	uint16_t received;
	loopback_start(ASC0_CON_M_ASYNC_8BIT, FRAME_RELOAD, 0);
	bool has_received = loopback_transfer(0x55, &received);
	loopback_stop();

	loopback_start(FRAME_CONTROL, FRAME_RELOAD, 0);
	ASC0_CON &= ~ASC0_CON_CON_R;
	ASC0_TBUF = 0x55;
	bool has_transmitted = test_wait_for_flag(&IRQ_CONTROL(ASC0_TX_IRQ), ITC_IC_IR, 5);
	loopback_stop();

	test_category("Disabled parts");
	test_check("REN=0 stops the receiver", !has_received);
	test_check("R=0 stops the transmitter", !has_transmitted);
}

static void test_transmit_buffer(void) {
	loopback_start(FRAME_CONTROL | ASC0_CON_OEN, FRAME_RELOAD, 0);
	uint16_t values[2] = { 0, 0 };
	stopwatch_t start = stopwatch_get();
	ASC0_TBUF = 0x31;
	test_wait_for_flag(&IRQ_CONTROL(ASC0_TB_IRQ), ITC_IC_IR, 1);
	ASC0_TBUF = 0x32;
	uint32_t times_us[2];
	for (uint16_t index = 0; index < ARRAY_SIZE(values); index++) {
		times_us[index] = wait_for_request_us(&IRQ_CONTROL(ASC0_RX_IRQ), start);
		IRQ_CONTROL(ASC0_RX_IRQ) = 0;
		values[index] = ASC0_RBUF;
	}
	loopback_stop();

	test_category("Transmit buffer");
	printf("# received after %lu us and %lu us\n", times_us[0], times_us[1]);
	test_eq_u32("the first character is not disturbed", 0x31, values[0]);
	test_eq_u32("the buffered character follows", 0x32, values[1]);
	test_check("there is no gap between them", is_close(times_us[1] - times_us[0], FRAME_US));
}

// The second character starts at a known time: right after the first one.
static void test_rate_change(void) {
	loopback_start(FRAME_CONTROL, FRAME_RELOAD, 0);
	ASC0_TBUF = 0xAA;
	test_wait_for_flag(&IRQ_CONTROL(ASC0_TB_IRQ), ITC_IC_IR, 1);
	ASC0_TBUF = 0x55;
	test_wait_for_flag(&IRQ_CONTROL(ASC0_RX_IRQ), ITC_IC_IR, 1);
	stopwatch_t start = stopwatch_get();
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	(void) ASC0_RBUF;
	test_delay_us(FRAME_US / 2);
	ASC0_BG = 2 * (FRAME_RELOAD + 1) - 1;
	uint32_t change_us = stopwatch_elapsed_us(start);
	uint32_t duration_us = wait_for_request_us(&IRQ_CONTROL(ASC0_RX_IRQ), start);
	uint16_t received = ASC0_RBUF;
	loopback_stop();

	test_category("Rate change inside a character");
	uint32_t expected_us = change_us + 2 * (FRAME_US - change_us);
	printf("# change after %lu us, %lu us in all, expected %lu us\n", change_us, duration_us, expected_us);
	test_eq_u32("the value is received", 0x55, received);
	test_check("the rest of the character is 2 times longer", is_close(duration_us, expected_us));
}

static void test_receiver_enable(void) {
	loopback_start(FRAME_CONTROL, FRAME_RELOAD, 0);
	ASC0_TBUF = 0x55;
	test_delay_us(FRAME_US / 2);
	ASC0_CON &= ~ASC0_CON_REN;
	test_delay_us(2 * FRAME_US);
	bool has_finished = (IRQ_CONTROL(ASC0_RX_IRQ) & ITC_IC_IR) != 0;
	uint16_t finished_value = ASC0_RBUF;
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	ASC0_TBUF = 0x66;
	test_delay_us(2 * FRAME_US);
	bool has_ignored = !(IRQ_CONTROL(ASC0_RX_IRQ) & ITC_IC_IR);
	ASC0_CON |= ASC0_CON_REN;
	uint16_t received = 0;
	bool has_received = loopback_transfer(0x77, &received);
	loopback_stop();

	test_category("Receiver enable");
	test_check("REN=0 inside a character lets it finish", has_finished && finished_value == 0x55);
	test_check("REN=0 ignores the next character", has_ignored);
	test_check("REN=1 receives again", has_received && received == 0x77);
}

static void test_wake_up(void) {
	loopback_start(ASC0_CON_M_ASYNC_WAKE_UP_8BIT | ASC0_CON_REN, FRAME_RELOAD, 0);
	uint16_t received = 0;
	bool has_data = loopback_transfer(0x055, &received);
	bool has_address = loopback_transfer(0x155, &received);
	loopback_stop();

	test_category("Wake-up mode");
	test_check("a character with the bit 9 clear is ignored", !has_data);
	test_check("a character with the bit 9 set is received", has_address && received == 0x155);
}

static void test_synchronous(void) {
	loopback_start(ASC0_CON_M_SYNC_8BIT | ASC0_CON_REN, SYNC_RELOAD, 0);
	uint16_t received = 0;
	bool has_received = loopback_transfer(0xA5, &received);
	bool is_enabled = (ASC0_CON & ASC0_CON_REN) != 0;
	uint32_t duration_us = loopback_measure_us(CHARACTERS);
	loopback_stop();

	test_category("Synchronous mode");
	uint32_t expected_us = characters_to_us(9, 8 * (SYNC_RELOAD + 1));
	printf("# %u characters: %lu us, expected %lu us\n", CHARACTERS, duration_us, expected_us);
	test_check("the loop returns the character", has_received && received == 0xA5);
	test_check("the reception clears REN", !is_enabled);
	test_check("a character has 8 bits and a pause of one bit", is_close(duration_us, expected_us));
}

static void test_irda(void) {
	uint16_t received[3] = { 0xFFFF, 0xFFFF, 0xFFFF };
	loopback_start(ASC0_CON_M_ASYNC_IRDA_8BIT | ASC0_CON_REN | ASC0_CON_FEN, FRAME_RELOAD, 0);
	ASC0_PWM = ASC0_PWM_IRPW_BIT_TIME_3_16;
	loopback_transfer(0xA5, &received[0]);
	ASC0_PWM = ASC0_PWM_IRPW_PW_VALUE | IRDA_PULSE_WIDTH;
	loopback_transfer(0x5A, &received[1]);
	ASC0_PWM = ASC0_PWM_IRPW_PW_VALUE;
	bool has_received = loopback_transfer(0x55, &received[2]);
	ASC0_PWM = 0;
	loopback_stop();

	test_category("IrDA mode");
	test_eq_u32("the value with pulses of 3/16 of a bit", 0xA5, received[0]);
	test_eq_u32("the value with pulses of a fixed width", 0x5A, received[1]);
	test_check("a fixed width of 0 makes no pulses", !has_received);
}

int main(void) {
	test_start("Serial interface ASC0");
	irq_set_handler(ASC0_TX_IRQ, handle_transmit);
	irq_set_handler(ASC0_TB_IRQ, handle_buffer);
	irq_set_handler(ASC0_RX_IRQ, handle_receive);
	irq_set_handler(ASC0_ERR_IRQ, handle_error);

	test_frames();
	test_rates();
	test_request_times();
	test_interrupts();
	test_disabled();
	test_transmit_buffer();
	test_rate_change();
	test_receiver_enable();
	test_wake_up();
	test_synchronous();
	test_irda();
	return test_finish();
}
