#include "asc0/loopback.h"
#include "irq.h"
#include "test.h"

#define FIFO_SIZE 8
#define FRAME_RELOAD 27
#define FRAME_US 345
#define BLOCK_RELOAD 6
#define BLOCK_SIZE 512
#define BLOCK_TIMEOUT_US 150000
#define FIFO_OFF 0
#define RX_FIFO ASC0_RXFCON_RXFEN
#define RX_TRANSPARENT (ASC0_RXFCON_RXFEN | ASC0_RXFCON_RXTMEN)
#define TX_FIFO ASC0_TXFCON_TXFEN
#define TX_TRANSPARENT (ASC0_TXFCON_TXFEN | ASC0_TXFCON_TXTMEN)
#define RX_TRIGGER(level) ((level) << ASC0_RXFCON_RXFITL_SHIFT)
#define TX_TRIGGER(level) ((level) << ASC0_TXFCON_TXFITL_SHIFT)

struct block_case {
	const char *name;
	uint16_t receive_control;
	uint16_t transmit_control;
};

static const struct block_case BLOCK_CASES[] = {
	{ "a block without FIFOs", FIFO_OFF, FIFO_OFF },
	{ "a block through the FIFOs", RX_FIFO | RX_TRIGGER(4), TX_FIFO | TX_TRIGGER(4) },
	{ "a block through the transparent FIFOs", RX_TRANSPARENT, TX_TRANSPARENT },
};

static void fifo_start(uint16_t receive_control, uint16_t transmit_control, uint16_t reload) {
	loopback_start(ASC0_CON_M_ASYNC_8BIT | ASC0_CON_REN | ASC0_CON_OEN, reload, 0);
	ASC0_RXFCON = receive_control;
	ASC0_TXFCON = transmit_control;
}

static void fifo_stop(void) {
	ASC0_RXFCON = FIFO_OFF;
	ASC0_TXFCON = FIFO_OFF;
	loopback_stop();
}

static uint16_t get_receive_level(void) {
	return ASC0_FSTAT & ASC0_FSTAT_RXFFL;
}

static uint16_t get_transmit_level(void) {
	return (ASC0_FSTAT & ASC0_FSTAT_TXFFL) >> ASC0_FSTAT_TXFFL_SHIFT;
}

static bool take_request(volatile uint16_t __sfr *control) {
	test_settle();
	if (!(*control & ITC_IC_IR))
		return false;
	*control &= ~ITC_IC_IR;
	return true;
}

static void send_and_wait(uint16_t value) {
	ASC0_TBUF = value;
	test_delay_us(2 * FRAME_US);
}

// The first character goes to the shift register at once, the next ones fill the FIFO.
static void test_transmit_overflow(void) {
	uint16_t levels[FIFO_SIZE + 2];
	uint16_t values[FIFO_SIZE + 1];
	fifo_start(FIFO_OFF, TX_FIFO | TX_TRIGGER(1), FRAME_RELOAD);
	for (uint16_t index = 0; index <= FIFO_SIZE; index++) {
		ASC0_TBUF = 0x40 + index;
		levels[index] = get_transmit_level();
	}
	bool has_early_error = take_request(&IRQ_CONTROL(ASC0_ERR_IRQ));
	ASC0_TBUF = 0x7F;
	levels[FIFO_SIZE + 1] = get_transmit_level();
	bool has_error = take_request(&IRQ_CONTROL(ASC0_ERR_IRQ));
	bool has_flag = (ASC0_CON & ASC0_CON_OE) != 0;
	for (uint16_t index = 0; index < ARRAY_SIZE(values); index++) {
		test_wait_for_flag(&IRQ_CONTROL(ASC0_RX_IRQ), ITC_IC_IR, 5);
		IRQ_CONTROL(ASC0_RX_IRQ) = 0;
		values[index] = ASC0_RBUF;
	}
	uint16_t final_level = get_transmit_level();
	fifo_stop();

	test_category("Transmit FIFO");
	for (uint16_t index = 0; index <= FIFO_SIZE; index++)
		test_eq_u32("each written character raises the level", index, levels[index]);
	test_check("a full FIFO is not an error", !has_early_error);
	test_eq_u32("the level stays at the maximum", FIFO_SIZE, levels[FIFO_SIZE + 1]);
	test_check("a write to the full FIFO raises OE and the error request", has_error && has_flag);
	for (uint16_t index = 0; index < FIFO_SIZE; index++)
		test_eq_u32("the characters keep their order", 0x40 + index, values[index]);
	test_eq_u32("the extra character replaces the last one", 0x7F, values[FIFO_SIZE]);
	test_eq_u32("the FIFO is empty at the end", 0, final_level);
}

static void test_receive_overflow(void) {
	uint16_t levels[FIFO_SIZE + 1];
	uint16_t values[FIFO_SIZE];
	fifo_start(RX_FIFO | RX_TRIGGER(1), FIFO_OFF, FRAME_RELOAD);
	for (uint16_t index = 0; index < FIFO_SIZE; index++) {
		send_and_wait(0x40 + index);
		levels[index] = get_receive_level();
	}
	bool has_early_error = take_request(&IRQ_CONTROL(ASC0_ERR_IRQ));
	(void) take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
	send_and_wait(0x7F);
	levels[FIFO_SIZE] = get_receive_level();
	bool has_error = take_request(&IRQ_CONTROL(ASC0_ERR_IRQ));
	bool has_receive_request = take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
	bool has_flag = (ASC0_CON & ASC0_CON_OE) != 0;
	ASC0_CON &= ~ASC0_CON_OE;
	for (uint16_t index = 0; index < FIFO_SIZE; index++)
		values[index] = ASC0_RBUF;
	uint16_t empty_level = get_receive_level();
	bool has_late_error = take_request(&IRQ_CONTROL(ASC0_ERR_IRQ));
	(void) ASC0_RBUF;
	uint16_t underflow_level = get_receive_level();
	bool has_underflow = take_request(&IRQ_CONTROL(ASC0_ERR_IRQ));
	bool has_underflow_flag = (ASC0_CON & ASC0_CON_OE) != 0;
	fifo_stop();

	test_category("Receive FIFO");
	for (uint16_t index = 0; index < FIFO_SIZE; index++)
		test_eq_u32("each received character raises the level", index + 1, levels[index]);
	test_check("a full FIFO is not an error", !has_early_error);
	test_eq_u32("the level stays at the maximum", FIFO_SIZE, levels[FIFO_SIZE]);
	test_check("a character for the full FIFO raises OE and the error request", has_error && has_flag);
	test_check("it raises the receive request too", has_receive_request);
	for (uint16_t index = 0; index < FIFO_SIZE - 1; index++)
		test_eq_u32("the characters keep their order", 0x40 + index, values[index]);
	test_eq_u32("the extra character replaces the last one", 0x7F, values[FIFO_SIZE - 1]);
	test_eq_u32("the reads empty the FIFO", 0, empty_level);
	test_check("reading the last character is not an error", !has_late_error);
	test_eq_u32("the empty FIFO stays empty after a read", 0, underflow_level);
	test_check("reading the empty FIFO raises OE and the error request", has_underflow && has_underflow_flag);
}

static void test_receive_trigger(void) {
	bool has_request[4];
	fifo_start(RX_FIFO | RX_TRIGGER(3), FIFO_OFF, FRAME_RELOAD);
	for (uint16_t index = 0; index < ARRAY_SIZE(has_request); index++) {
		send_and_wait(index);
		has_request[index] = take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
	}
	(void) ASC0_RBUF;
	bool has_read_request = take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
	fifo_stop();

	test_category("Receive trigger level 3");
	test_check("no request below the level", !has_request[0] && !has_request[1]);
	test_check("a request at the level", has_request[2]);
	test_check("a request for each character above the level", has_request[3]);
	test_check("reading RBUF makes no request", !has_read_request);
}

static void test_transmit_trigger(void) {
	uint16_t buffer_levels[FIFO_SIZE];
	uint16_t buffer_requests = 0;
	uint16_t transmit_requests = 0;
	fifo_start(FIFO_OFF, TX_FIFO | TX_TRIGGER(3), FRAME_RELOAD);
	for (uint16_t index = 0; index < 7; index++)
		ASC0_TBUF = index;
	(void) take_request(&IRQ_CONTROL(ASC0_TB_IRQ));
	(void) take_request(&IRQ_CONTROL(ASC0_TX_IRQ));
	stopwatch_t start = stopwatch_get();
	while (stopwatch_elapsed_us(start) < 8 * FRAME_US) {
		if (take_request(&IRQ_CONTROL(ASC0_TB_IRQ)) && buffer_requests < FIFO_SIZE)
			buffer_levels[buffer_requests++] = get_transmit_level();
		if (take_request(&IRQ_CONTROL(ASC0_TX_IRQ)))
			transmit_requests++;
	}
	fifo_stop();

	test_category("Transmit trigger level 3");
	test_eq_u32("buffer requests at the level and below", 4, buffer_requests);
	for (uint16_t index = 0; index < buffer_requests; index++)
		test_eq_u32("the level at a buffer request", 3 - index, buffer_levels[index]);
	test_eq_u32("transmit requests at the level and below", 4, transmit_requests);
}

static void test_flush(void) {
	fifo_start(RX_FIFO | RX_TRIGGER(1), FIFO_OFF, FRAME_RELOAD);
	send_and_wait(1);
	send_and_wait(2);
	ASC0_RXFCON |= ASC0_RXFCON_RXFFLU;
	uint16_t flushed_level = get_receive_level();
	send_and_wait(3);
	uint16_t value = ASC0_RBUF;
	send_and_wait(4);
	ASC0_CON &= ~ASC0_CON_REN;
	uint16_t stopped_level = get_receive_level();
	ASC0_RXFCON = FIFO_OFF;
	ASC0_RXFCON = RX_FIFO | RX_TRIGGER(1);
	uint16_t disabled_level = get_receive_level();
	fifo_stop();

	fifo_start(RX_FIFO | RX_TRIGGER(1), TX_FIFO | TX_TRIGGER(1), FRAME_RELOAD);
	for (uint16_t index = 0; index < 4; index++)
		ASC0_TBUF = 0x10 + index;
	uint16_t filled_level = get_transmit_level();
	ASC0_TXFCON |= ASC0_TXFCON_TXFFLU;
	uint16_t flushed_transmit_level = get_transmit_level();
	test_delay_us(5 * FRAME_US);
	uint16_t received_level = get_receive_level();
	uint16_t running_value = ASC0_RBUF;
	fifo_stop();

	test_category("Flush");
	test_eq_u32("RXFFLU empties the receive FIFO", 0, flushed_level);
	test_eq_u32("the next character is received", 3, value);
	test_eq_u32("REN=0 keeps the receive FIFO", 1, stopped_level);
	test_eq_u32("RXFEN=0 empties the receive FIFO", 0, disabled_level);
	test_eq_u32("the transmit FIFO was filled", 3, filled_level);
	test_eq_u32("TXFFLU empties the transmit FIFO", 0, flushed_transmit_level);
	test_check("the running character is finished", received_level == 1 && running_value == 0x10);
}

static void test_transparent_receive(void) {
	fifo_start(RX_TRANSPARENT | RX_TRIGGER(FIFO_SIZE), FIFO_OFF, FRAME_RELOAD);
	send_and_wait(1);
	bool has_first = take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
	send_and_wait(2);
	bool has_second = take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
	(void) ASC0_RBUF;
	bool has_after_read = take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
	(void) ASC0_RBUF;
	bool has_after_last = take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
	fifo_stop();

	test_category("Transparent receive FIFO");
	test_check("the first character makes a request", has_first);
	test_check("the second unread character makes none", !has_second);
	test_check("a read makes a request while the FIFO has data", has_after_read);
	test_check("the last read makes none", !has_after_last);
}

static void test_transparent_transmit(void) {
	uint16_t requests = 0;
	loopback_start(ASC0_CON_M_ASYNC_8BIT | ASC0_CON_REN | ASC0_CON_OEN, FRAME_RELOAD, 0);
	ASC0_TXFCON = FIFO_OFF;
	(void) take_request(&IRQ_CONTROL(ASC0_TB_IRQ));
	ASC0_TXFCON = TX_TRANSPARENT;
	bool has_enable_request = take_request(&IRQ_CONTROL(ASC0_TB_IRQ));
	ASC0_TBUF = 0;
	(void) take_request(&IRQ_CONTROL(ASC0_TB_IRQ));
	for (uint16_t index = 1; index < FIFO_SIZE; index++) {
		ASC0_TBUF = index;
		if (take_request(&IRQ_CONTROL(ASC0_TB_IRQ)))
			requests++;
	}
	ASC0_TBUF = FIFO_SIZE;
	bool has_full_request = take_request(&IRQ_CONTROL(ASC0_TB_IRQ));
	uint16_t level = get_transmit_level();
	ASC0_TXFCON |= ASC0_TXFCON_TXFFLU;
	bool has_flush_request = take_request(&IRQ_CONTROL(ASC0_TB_IRQ));
	fifo_stop();

	test_category("Transparent transmit FIFO");
	test_check("enabling the FIFO makes a buffer request", has_enable_request);
	test_eq_u32("each write makes a buffer request while the FIFO has room", FIFO_SIZE - 1, requests);
	test_eq_u32("the last write fills the FIFO", FIFO_SIZE, level);
	test_check("the write that fills the FIFO makes none", !has_full_request);
	test_check("a flush makes a buffer request", has_flush_request);
}

static uint8_t get_block_byte(uint16_t index) {
	return (index * 29 + 0x53) ^ (index >> 3);
}

static void test_block(const struct block_case *block) {
	uint16_t sent = 0;
	uint16_t received = 0;
	uint16_t mismatches = 0;
	bool has_fifo = block->receive_control != FIFO_OFF;
	fifo_start(block->receive_control, block->transmit_control, BLOCK_RELOAD);
	stopwatch_t start = stopwatch_get();
	while (received < BLOCK_SIZE && stopwatch_elapsed_us(start) < BLOCK_TIMEOUT_US) {
		bool can_send = has_fifo ? get_transmit_level() < FIFO_SIZE : sent == received;
		if (sent < BLOCK_SIZE && can_send && sent - received < FIFO_SIZE)
			ASC0_TBUF = get_block_byte(sent++);
		bool can_read = has_fifo ? get_receive_level() != 0 : take_request(&IRQ_CONTROL(ASC0_RX_IRQ));
		if (can_read && ASC0_RBUF != get_block_byte(received++))
			mismatches++;
	}
	uint16_t errors = ASC0_CON & (ASC0_CON_PE | ASC0_CON_FE | ASC0_CON_OE);
	fifo_stop();

	test_category(block->name);
	test_eq_u32("all characters are received", BLOCK_SIZE, received);
	test_eq_u32("the characters keep their values and order", 0, mismatches);
	test_eq_u32("no error flags", 0, errors);
}

int main(void) {
	test_start("Serial interface ASC0, FIFOs");
	test_transmit_overflow();
	test_receive_overflow();
	test_receive_trigger();
	test_transmit_trigger();
	test_flush();
	test_transparent_receive();
	test_transparent_transmit();
	for (unsigned int index = 0; index < ARRAY_SIZE(BLOCK_CASES); index++)
		test_block(&BLOCK_CASES[index]);
	return test_finish();
}
