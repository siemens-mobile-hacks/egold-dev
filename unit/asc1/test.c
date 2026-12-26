#include "irq.h"
#include "test.h"

#define FRAME_RELOAD 27
#define FRAME_TIMEOUT_US 1000
#define IRDA_PULSE_WIDTH 42
#define FIFO_CHARACTERS 6
#define ASYNC_LOOP (ASC1_CON_M_ASYNC_8BIT | ASC1_CON_REN | ASC1_CON_OEN | ASC1_CON_LB | ASC1_CON_CON_R)
#define IRDA_LOOP (ASC1_CON_M_ASYNC_IRDA_8BIT | ASC1_CON_REN | ASC1_CON_LB | ASC1_CON_CON_R)

static volatile uint16_t transmit_count;
static volatile uint16_t receive_count;
static volatile uint16_t error_count;
static volatile uint16_t buffer_count;

__attribute__((interrupt(ASC1_TX_IRQ))) static void handle_transmit(void) {
	transmit_count++;
}

__attribute__((interrupt(ASC1_RX_IRQ))) static void handle_receive(void) {
	receive_count++;
}

__attribute__((interrupt(ASC1_ERR_IRQ))) static void handle_error(void) {
	error_count++;
}

__attribute__((interrupt(ASC1_TB_IRQ))) static void handle_buffer(void) {
	buffer_count++;
}

// The pins of the ASC1 stay ports, all characters go through the internal loop.
static void asc1_start(uint16_t control) {
	ASC1_CON = 0;
	ASC1_BG = FRAME_RELOAD;
	ASC1_FDV = 0;
	(void) ASC1_RBUF;
	ASC1_CON = control;
}

static void test_characters(void) {
	test_category("Characters");
	IRQ_CONTROL(ASC1_TX_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	IRQ_CONTROL(ASC1_RX_IRQ) = ITC_IC_IE | (6 << ITC_IC_ILVL_SHIFT);
	IRQ_CONTROL(ASC1_ERR_IRQ) = ITC_IC_IE | (7 << ITC_IC_ILVL_SHIFT);
	IRQ_CONTROL(ASC1_TB_IRQ) = ITC_IC_IE | (8 << ITC_IC_ILVL_SHIFT);
	asc1_start(ASYNC_LOOP);
	CORE_PSW |= CORE_PSW_IEN;
	ASC1_TBUF = 0xA5;
	test_delay_us(FRAME_TIMEOUT_US);
	test_eq_u32("the character is received", 0xA5, ASC1_RBUF);
	test_eq_u32("one transmit interrupt", 1, transmit_count);
	test_eq_u32("one receive interrupt", 1, receive_count);
	test_eq_u32("one buffer interrupt", 1, buffer_count);
	test_eq_u32("no error interrupt", 0, error_count);

	ASC1_TBUF = 1;
	test_delay_us(FRAME_TIMEOUT_US);
	ASC1_TBUF = 2;
	test_delay_us(FRAME_TIMEOUT_US);
	CORE_PSW &= ~CORE_PSW_IEN;
	test_eq_u32("an unread character sets OE", ASC1_CON_OE, ASC1_CON & ASC1_CON_OE);
	test_eq_u32("the overrun calls the error interrupt", 1, error_count);
	IRQ_CONTROL(ASC1_TX_IRQ) = 0;
	IRQ_CONTROL(ASC1_RX_IRQ) = 0;
	IRQ_CONTROL(ASC1_ERR_IRQ) = 0;
	IRQ_CONTROL(ASC1_TB_IRQ) = 0;
}

static void test_fifo(void) {
	test_category("FIFOs");
	asc1_start(ASYNC_LOOP);
	ASC1_RXFCON = ASC1_RXFCON_RXFEN | (1 << ASC1_RXFCON_RXFITL_SHIFT);
	ASC1_TXFCON = ASC1_TXFCON_TXFEN | (1 << ASC1_TXFCON_TXFITL_SHIFT);
	for (uint16_t index = 0; index < FIFO_CHARACTERS; index++)
		ASC1_TBUF = index;
	uint16_t filled = (ASC1_FSTAT & ASC1_FSTAT_TXFFL) >> ASC1_FSTAT_TXFFL_SHIFT;
	test_delay_us(FIFO_CHARACTERS * FRAME_TIMEOUT_US);
	uint16_t received = ASC1_FSTAT & ASC1_FSTAT_RXFFL;
	uint16_t mismatches = 0;
	for (uint16_t index = 0; index < FIFO_CHARACTERS; index++) {
		if (ASC1_RBUF != index)
			mismatches++;
	}
	ASC1_RXFCON = 0;
	ASC1_TXFCON = 0;
	test_eq_u32("one character goes to the shift register", FIFO_CHARACTERS - 1, filled);
	test_eq_u32("the receive FIFO has all characters", FIFO_CHARACTERS, received);
	test_eq_u32("the characters keep their order", 0, mismatches);
}

static bool has_received_pulses(uint16_t pulse) {
	asc1_start(0);
	ASC1_PWM = pulse;
	asc1_start(IRDA_LOOP);
	IRQ_CONTROL(ASC1_RX_IRQ) = 0;
	ASC1_TBUF = 0x5A;
	test_delay_us(FRAME_TIMEOUT_US);
	return (IRQ_CONTROL(ASC1_RX_IRQ) & ITC_IC_IR) != 0 && ASC1_RBUF == 0x5A;
}

static void test_irda(void) {
	test_category("IrDA mode");
	test_check("pulses of a fixed width", has_received_pulses(ASC1_PWM_IRPW_PW_VALUE | IRDA_PULSE_WIDTH));
	test_check("a fixed width of 0 makes no pulses", !has_received_pulses(ASC1_PWM_IRPW_PW_VALUE));
	test_check("pulses of 3/16 of a bit", has_received_pulses(ASC1_PWM_IRPW_BIT_TIME_3_16));
	ASC1_PWM = 0;
}

int main(void) {
	test_start("Serial interface ASC1");
	irq_set_handler(ASC1_TX_IRQ, handle_transmit);
	irq_set_handler(ASC1_RX_IRQ, handle_receive);
	irq_set_handler(ASC1_ERR_IRQ, handle_error);
	irq_set_handler(ASC1_TB_IRQ, handle_buffer);
	test_characters();
	test_fifo();
	test_irda();
	ASC1_CON = 0;
	return test_finish();
}
