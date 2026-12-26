#include "irq.h"
#include "pec.h"
#include "printf.h"
#include "test.h"

#define TRIGGER_IRQ GPT_T4_IRQ
#define WORDS 4
#define COUNT_ENDLESS 0xFF

static volatile uint16_t __huge source[WORDS];
static volatile uint16_t __huge destination[WORDS];
static volatile uint16_t interrupt_count;
static volatile uint16_t end_count;

__attribute__((interrupt(TRIGGER_IRQ))) static void handle_trigger(void) {
	interrupt_count++;
}

__attribute__((interrupt(PEC_EOP_IRQ))) static void handle_end(void) {
	end_count++;
}

static void raise_request(void) {
	IRQ_CONTROL(TRIGGER_IRQ) |= ITC_IC_IR;
	test_settle();
}

// The channels 0-3 serve the groups of the level 14, the channels 4-7 those of the level 15.
static void prepare_channel(uint16_t channel, uint16_t control) {
	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	PEC_PECC0_(channel) = 0;
	for (uint16_t index = 0; index < WORDS; index++) {
		source[index] = 0x1102 + index * 0x1111;
		destination[index] = 0xFFFF;
	}
	uint32_t source_address = (uint32_t) source;
	uint32_t destination_address = (uint32_t) destination;
	PEC_POINTERS[channel].source = source_address;
	PEC_POINTERS[channel].destination = destination_address;
	PEC_PECSN0_(channel) = ((source_address >> 16) << PEC_PECSN0__SRC_SHIFT) |
		((destination_address >> 16) << PEC_PECSN0__DST_SHIFT);
	PEC_PECC0_(channel) = control;
	interrupt_count = 0;
	end_count = 0;
	uint16_t level = 14 + channel / PEC_CHANNELS_PER_LEVEL;
	uint16_t group = channel % PEC_CHANNELS_PER_LEVEL;
	IRQ_CONTROL(TRIGGER_IRQ) = ITC_IC_IE | (level << ITC_IC_ILVL_SHIFT) | (group << ITC_IC_GLVL_SHIFT);
}

static void test_channel(uint16_t channel) {
	prepare_channel(channel, PEC_PECC0__INC_DST | 3);
	raise_request();
	printf("# channel %u\n", channel);
	test_eq_u32("one word is copied between the segments", 0x1102, destination[0]);
	test_eq_u32("the count decreases", 2, PEC_PECC0_(channel) & PEC_PECC0__COUNT);
	test_eq_u32("no interrupt before the last transfer", 0, interrupt_count);
	test_check("the transfer clears the request", !(IRQ_CONTROL(TRIGGER_IRQ) & ITC_IC_IR));
	PEC_PECC0_(channel) = 0;
}

static void test_increment(void) {
	test_category("Pointer increment");
	prepare_channel(0, PEC_PECC0__INC_DST | 4);
	raise_request();
	raise_request();
	test_eq_u32("INC_DST repeats the source word", 0x1102, destination[1]);
	test_eq_u32("INC_DST moves the destination pointer by 2", (uint16_t) (uint32_t) &destination[2],
		PEC_POINTERS[0].destination);

	prepare_channel(0, PEC_PECC0__INC_SRC | 4);
	raise_request();
	raise_request();
	test_eq_u32("INC_SRC overwrites the destination word", 0x2213, destination[0]);
	test_eq_u32("INC_SRC keeps the next word", 0xFFFF, destination[1]);

	prepare_channel(0, PEC_PECC0__INC_SRC | PEC_PECC0__BWT | 4);
	raise_request();
	raise_request();
	test_eq_u32("a byte transfer writes one byte", 0xFF11, destination[0]);
	test_eq_u32("a byte transfer moves the source pointer by 1", (uint16_t) ((uint32_t) source + 2),
		PEC_POINTERS[0].source);
}

static void test_count(void) {
	test_category("Transfer count");
	prepare_channel(0, PEC_PECC0__INC_DST | 2);
	raise_request();
	test_eq_u32("the first of two transfers has no interrupt", 0, interrupt_count);
	raise_request();
	test_eq_u32("the last transfer is done", 0x1102, destination[1]);
	test_eq_u32("the last transfer calls the interrupt", 1, interrupt_count);
	raise_request();
	test_eq_u32("the count 0 is an ordinary interrupt", 2, interrupt_count);
	test_eq_u32("the count 0 transfers nothing", 0xFFFF, destination[2]);

	prepare_channel(0, COUNT_ENDLESS);
	raise_request();
	raise_request();
	test_eq_u32("the count FF does not decrease", COUNT_ENDLESS, PEC_PECC0_0 & PEC_PECC0__COUNT);

	IRQ_CONTROL(PEC_EOP_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	PEC_PECISNC = PEC_PECISNC_C0IE;
	prepare_channel(0, PEC_PECC0__EOPINT | 1);
	raise_request();
	printf("# EOPINT: PECISNC=%04X\n", PEC_PECISNC);
	test_eq_u32("EOPINT replaces the interrupt of the source", 0, interrupt_count);
	test_eq_u32("EOPINT calls the end of PEC interrupt once", 1, end_count);
	PEC_PECISNC = 0;
	IRQ_CONTROL(PEC_EOP_IRQ) = 0;
}

static void test_core_level(void) {
	test_category("Core level");
	prepare_channel(0, 4);
	CORE_PSW |= 14u << CORE_PSW_ILVL_SHIFT;
	test_settle();
	raise_request();
	test_eq_u32("the core level 14 blocks the channel 0", 0xFFFF, destination[0]);
	CORE_PSW &= ~CORE_PSW_ILVL;
	test_settle();
	test_eq_u32("the core level 0 releases it", 0x1102, destination[0]);
}

int main(void) {
	test_start("Peripheral event controller");
	GPT_T4CON = 0;
	irq_set_handler(TRIGGER_IRQ, handle_trigger);
	irq_set_handler(PEC_EOP_IRQ, handle_end);
	CORE_PSW |= CORE_PSW_IEN;

	test_category("Channels");
	test_channel(0);
	test_channel(3);
	test_channel(4);
	test_channel(7);
	test_increment();
	test_count();
	test_core_level();

	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	PEC_PECC0_0 = 0;
	CORE_PSW &= ~CORE_PSW_IEN;
	return test_finish();
}
