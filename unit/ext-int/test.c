#include "irq.h"
#include "printf.h"
#include "test.h"

#define CHARACTER_US 500

struct source_case {
	const char *name;
	uint16_t edge;
	uint16_t source;
	uint16_t requests;
};

// The input A is a pin, which is low on the C60. The input B is the receive request of the ASC0.
static const struct source_case SOURCE_CASES[] = {
	{ "no edge", SCU_EXICON_EXI0ES_DISABLED, SCU_EXISEL_EXI0SS_B, 0 },
	{ "the pin", SCU_EXICON_EXI0ES_RISING_EDGE, SCU_EXISEL_EXI0SS_A, 0 },
	{ "the ASC0", SCU_EXICON_EXI0ES_RISING_EDGE, SCU_EXISEL_EXI0SS_B, 2 },
	{ "the pin or the ASC0", SCU_EXICON_EXI0ES_RISING_EDGE, SCU_EXISEL_EXI0SS_A_OR_B, 2 },
	{ "the pin and the ASC0", SCU_EXICON_EXI0ES_RISING_EDGE, SCU_EXISEL_EXI0SS_A_AND_B, 0 },
};

static volatile uint16_t interrupt_count;

__attribute__((interrupt(SCU_FEX0_IRQ))) static void handle_interrupt(void) {
	interrupt_count++;
}

// Every character has several edges on the line, but only one receive request.
static uint16_t count_interrupts(uint16_t edge, uint16_t source) {
	SCU_EXICON = edge;
	SCU_EXISEL = source;
	test_settle();
	interrupt_count = 0;
	IRQ_CONTROL(SCU_FEX0_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	for (uint16_t index = 0; index < 2; index++) {
		ASC0_TBUF = 0x55;
		test_delay_us(CHARACTER_US);
		(void) ASC0_RBUF;
	}
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(SCU_FEX0_IRQ) = 0;
	SCU_EXICON = 0;
	SCU_EXISEL = 0;
	return interrupt_count;
}

int main(void) {
	test_start("External interrupts");
	irq_set_handler(SCU_FEX0_IRQ, handle_interrupt);
	uint16_t counts[ARRAY_SIZE(SOURCE_CASES)];
	test_delay_us(CHARACTER_US);
	ASC0_CON |= ASC0_CON_LB;
	for (unsigned int index = 0; index < ARRAY_SIZE(SOURCE_CASES); index++)
		counts[index] = count_interrupts(SOURCE_CASES[index].edge, SOURCE_CASES[index].source);
	ASC0_CON &= ~ASC0_CON_LB;
	printf("\n");

	test_category("Interrupts of two characters");
	for (unsigned int index = 0; index < ARRAY_SIZE(SOURCE_CASES); index++)
		test_eq_u32(SOURCE_CASES[index].name, SOURCE_CASES[index].requests, counts[index]);
	return test_finish();
}
