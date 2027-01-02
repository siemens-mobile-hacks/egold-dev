#include "loopback.h"
#include "irq.h"
#include "pec.h"
#include "printf.h"
#include "test.h"

#define RELOAD 999
#define BIT_US 154
#define WORD_BITS 16
#define WORD_US (WORD_BITS * BIT_US)
#define POLL_US 20
#define ERROR_FLAGS (SSC_CON_TE | SSC_CON_RE | SSC_CON_PE | SSC_CON_BE)
#define STREAM_BYTES 64
#define STREAM_RELOAD 10
#define STREAM_US (STREAM_BYTES * 8UL * 2 * (STREAM_RELOAD + 1) / (CPU_OSC_FREQ / 1000000))
#define PEC_LEVEL 14
#define TRANSMIT_CHANNEL 2
#define RECEIVE_CHANNEL 3

static volatile bool is_stream_received;

__attribute__((interrupt(SSC_TX_IRQ))) static void handle_transmit_end(void) {
}

__attribute__((interrupt(SSC_RX_IRQ))) static void handle_receive_end(void) {
	is_stream_received = true;
}

static bool has_request(volatile uint16_t __sfr *control) {
	test_settle();
	return (*control & ITC_IC_IR) != 0;
}

static uint32_t wait_for_request(volatile uint16_t __sfr *control, stopwatch_t start) {
	test_wait_for_flag(control, ITC_IC_IR, 10);
	return stopwatch_elapsed_us(start);
}

static void test_word_requests(void) {
	ssc_loopback_start(SSC_CON_BM_16, RELOAD);
	bool has_early_request = has_request(&IRQ_CONTROL(SSC_TX_IRQ)) || has_request(&IRQ_CONTROL(SSC_RX_IRQ));
	SSC_TB = 0x1234;
	stopwatch_t start = stopwatch_get();
	uint32_t transmit_us = wait_for_request(&IRQ_CONTROL(SSC_TX_IRQ), start);
	IRQ_CONTROL(SSC_TX_IRQ) = 0;
	uint32_t receive_us = wait_for_request(&IRQ_CONTROL(SSC_RX_IRQ), start);
	bool has_second_request = has_request(&IRQ_CONTROL(SSC_TX_IRQ));
	bool has_error = has_request(&IRQ_CONTROL(SSC_ERR_IRQ));

	test_category("Requests of one word");
	printf("# TX after %lu us, RX after %lu us, a word is %u us\n", transmit_us, receive_us, WORD_US);
	test_check("enabling the SSC raises no request", !has_early_request);
	test_check("TX comes within the first bit", transmit_us <= BIT_US + POLL_US);
	test_check("RX comes at the end of the word",
		test_in_range(receive_us, WORD_US, WORD_US + BIT_US / 2 + POLL_US));
	test_check("the end of the word raises no second TX", !has_second_request);
	test_check("a good word raises no error", !has_error);
}

static void overrun(uint16_t control) {
	uint16_t received;
	ssc_loopback_start(SSC_CON_BM_16 | control, RELOAD);
	SSC_TB = 0x1111;
	test_wait_for_flag(&IRQ_CONTROL(SSC_RX_IRQ), ITC_IC_IR, 10);
	IRQ_CONTROL(SSC_RX_IRQ) = 0;
	ssc_loopback_transfer(0x2222, &received);
}

static void test_receive_error(void) {
	test_category("Word that was not read");
	overrun(0);
	test_eq_u32("RE is set without REN", SSC_CON_RE, SSC_CON & ERROR_FLAGS);
	test_check("no request without REN", !has_request(&IRQ_CONTROL(SSC_ERR_IRQ)));

	overrun(SSC_CON_REN);
	test_eq_u32("RE is set with REN", SSC_CON_RE, SSC_CON & ERROR_FLAGS);
	test_check("REN allows the request", has_request(&IRQ_CONTROL(SSC_ERR_IRQ)));
	IRQ_CONTROL(SSC_ERR_IRQ) = 0;

	uint16_t received = 0;
	test_eq_u32("RB has the last word", 0x2222, SSC_RB);
	ssc_loopback_transfer(0x3333, &received);
	test_eq_u32("a good word keeps RE", SSC_CON_RE, SSC_CON & ERROR_FLAGS);
	test_check("a good word raises no error", !has_request(&IRQ_CONTROL(SSC_ERR_IRQ)));

	SSC_CON = SSC_CON_EN | SSC_CON_MS_MASTER | SSC_CON_RE;
	test_eq_u32("CON written with RE = 1 keeps RE", SSC_CON_RE, SSC_CON & ERROR_FLAGS);
	SSC_CON = SSC_CON_EN | SSC_CON_MS_MASTER;
	test_eq_u32("CON written with RE = 0 clears RE", 0, SSC_CON & ERROR_FLAGS);
}

static void configure_channel(uint16_t channel, uint32_t from, uint32_t to, uint16_t control) {
	PEC_PECSN0_(channel) = ((from >> 16) << PEC_PECSN0__SRC_SHIFT) | ((to >> 16) << PEC_PECSN0__DST_SHIFT);
	PEC_PECC0_(channel) = control;
	PEC_POINTERS[channel].source = from;
	PEC_POINTERS[channel].destination = to;
}

// Software raises the first request of the transmitter, and the PEC writes all bytes.
static void test_stream(void) {
	static uint8_t __huge sent[STREAM_BYTES];
	static volatile uint8_t __huge received[STREAM_BYTES];
	for (uint16_t index = 0; index < STREAM_BYTES; index++) {
		sent[index] = index * 37 + 11;
		received[index] = 0;
	}
	uint16_t saved = CGU_MOD_CLK;
	CGU_MOD_CLK = (saved & ~CGU_MOD_CLK_SSC) | CGU_MOD_CLK_SSC_DIV1_01;
	ssc_loopback_start(SSC_CON_BM_8 | SSC_CON_HB_MSB | SSC_CON_PH_1, STREAM_RELOAD);
	configure_channel(TRANSMIT_CHANNEL, (uint32_t) sent, (uint16_t) &SSC_TB,
		PEC_PECC0__BWT | PEC_PECC0__INC_SRC | STREAM_BYTES);
	configure_channel(RECEIVE_CHANNEL, (uint16_t) &SSC_RB, (uint32_t) received,
		PEC_PECC0__BWT | PEC_PECC0__INC_DST | STREAM_BYTES);
	is_stream_received = false;
	irq_set_handler(SSC_TX_IRQ, handle_transmit_end);
	irq_set_handler(SSC_RX_IRQ, handle_receive_end);
	CORE_PSW |= CORE_PSW_IEN;
	IRQ_CONTROL(SSC_RX_IRQ) = ITC_IC_IE | (PEC_LEVEL << ITC_IC_ILVL_SHIFT) | RECEIVE_CHANNEL;
	stopwatch_t start = stopwatch_get();
	IRQ_CONTROL(SSC_TX_IRQ) = ITC_IC_IR | ITC_IC_IE | (PEC_LEVEL << ITC_IC_ILVL_SHIFT) | TRANSMIT_CHANNEL;
	uint32_t elapsed_us;
	do {
		elapsed_us = stopwatch_elapsed_us(start);
	} while (!is_stream_received && elapsed_us < 4 * STREAM_US);
	CORE_PSW &= ~CORE_PSW_IEN;
	bool has_overrun = (SSC_CON & SSC_CON_RE) != 0;
	ssc_loopback_stop();
	configure_channel(TRANSMIT_CHANNEL, 0, 0, 0);
	configure_channel(RECEIVE_CHANNEL, 0, 0, 0);
	CGU_MOD_CLK = saved;

	uint16_t matches = 0;
	for (uint16_t index = 0; index < STREAM_BYTES; index++) {
		if (received[index] == sent[index])
			matches++;
	}

	test_category("Bytes through the PEC");
	printf("# %u bytes in %lu us, without gaps %lu us\n", STREAM_BYTES, elapsed_us, STREAM_US);
	test_check("the last byte interrupts", is_stream_received);
	test_eq_u32("all bytes are received", STREAM_BYTES, matches);
	test_check("every byte is read in time", !has_overrun);
	test_check("the bytes have no gaps", test_in_range(elapsed_us, STREAM_US, STREAM_US * 105 / 100 + POLL_US));
}

int main(void) {
	test_start("SSC interrupts");
	test_word_requests();
	test_receive_error();
	test_stream();
	ssc_loopback_stop();
	return test_finish();
}
