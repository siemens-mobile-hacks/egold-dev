#include "asc0/loopback.h"
#include "irq.h"
#include "pec.h"
#include "printf.h"
#include "test.h"
#include "timing.h"

#define TRIGGER_IRQ GPT_T4_IRQ
#define SECOND_IRQ GPT_T5_IRQ
#define WORDS 4
#define COUNT_ENDLESS 0xFF
#define CHANNELS 16
#define LINKED (PEC_PECC0__CL | PEC_PECC0__EOPINT | PEC_PECC0__INC_DST)
#define SEGMENT_END 0x4FFFEUL
#define SEGMENT_START 0x40000UL
#define T6_FASTEST (GPT_T6CON_BPS2_DIV2 | GPT_T6CON_T6R)
#define T6_CLOCKS 2
#define XBUS_RAM 0xE800
#define XBUS_RAM_WINDOW 0x0E82
#define INTERNAL_RAM 0xF700UL
#define EXTERNAL_RAM 0x60000UL
#define WORD(address) (*(volatile uint16_t __huge *) (address))
// T4 overflows after 10 ms and T5 after 40 ms.
#define IDLE_PRESCALER 3
#define T4_TICKS 4063
#define T5_TICKS 32500
#define T5_US 40000
#define SERIAL_BYTES 9
#define SERIAL_CONTROL (ASC0_CON_M_ASYNC_8BIT | ASC0_CON_REN | ASC0_CON_OEN)
#define SERIAL_RELOAD 27
#define SERIAL_CHARACTER_TICKS (10 * 16 * (SERIAL_RELOAD + 1) * 2 / STOPWATCH_DIVIDER)

uint16_t time_requests(void);

struct odd_case {
	const char *name;
	uint32_t address;
	uint16_t read_trap;
	uint16_t read;
	uint16_t written;
};

// The source of an odd destination has the word 1102.
static const struct odd_case ODD_CASES[] = {
	{ "on-chip SRAM", SEGMENT_START, CORE_TFR_ILLOPA, 0x0012, 0x1102 },
	{ "external RAM", EXTERNAL_RAM, CORE_TFR_ILLOPA, 0x0012, 0x1134 },
	{ "internal RAM", INTERNAL_RAM, CORE_TFR_ILLOPA, 0x0012, 0x1102 },
	{ "X-Bus RAM", XBUS_RAM, CORE_TFR_ILLOPA, 0x0012, 0x1102 },
	{ "SFR CAPREL", (uint16_t) &GPT_CAPREL, 0, 0x0012, 0x1102 },
};

static volatile uint16_t __huge source[WORDS];
static volatile uint16_t __huge destination[WORDS];
static volatile uint16_t interrupt_count;
static volatile uint16_t end_count;
static volatile uint16_t transmit_end_count;
static volatile uint16_t receive_end_count;
static volatile uint16_t trap_flags;

__attribute__((interrupt(TRIGGER_IRQ))) static void handle_trigger(void) {
	interrupt_count++;
}

__attribute__((interrupt(PEC_EOP_IRQ))) static void handle_end(void) {
	end_count++;
}

__attribute__((interrupt(SECOND_IRQ))) static void handle_second(void) {
}

__attribute__((interrupt(ASC0_TBUF_IRQ))) static void handle_transmit_end(void) {
	transmit_end_count++;
}

__attribute__((interrupt(ASC0_RX_IRQ))) static void handle_receive_end(void) {
	receive_end_count++;
}

__attribute__((interrupt(TRAP_CLASS_B))) static void handle_class_b(void) {
	trap_flags = CORE_TFR;
	CORE_TFR = 0;
}

static void raise_request(void) {
	IRQ_CONTROL(TRIGGER_IRQ) |= ITC_IC_IR;
	test_settle();
}

// The channels 0-3 and 8-11 serve the level 14, the channels 4-7 and 12-15 the level 15.
static uint16_t channel_level(uint16_t channel) {
	return 14 + (channel / PEC_CHANNELS_PER_LEVEL) % 2;
}

static uint16_t channel_group(uint16_t channel) {
	return (channel % PEC_CHANNELS_PER_LEVEL) | (channel < 8 ? 0 : ITC_IC_GPX);
}

static void configure_channel(uint16_t channel, uint32_t from, uint32_t to, uint16_t control) {
	uint16_t segments = ((from >> 16) << PEC_PECSN0__SRC_SHIFT) | ((to >> 16) << PEC_PECSN0__DST_SHIFT);
	volatile struct pec_pointers __huge *pointers;
	if (channel < 8) {
		pointers = &PEC_POINTERS[channel];
		PEC_PECSN0_(channel) = segments;
		PEC_PECC0_(channel) = control;
	} else if (channel < 12) {
		pointers = &PEC_POINTERS_8[channel - 8];
		PEC_PECSN8_(channel - 8) = segments;
		PEC_PECC8_(channel - 8) = control;
	} else {
		pointers = &PEC_POINTERS_12[channel - 12];
		PEC_PECSN12_(channel - 12) = segments;
		PEC_PECC12_(channel - 12) = control;
	}
	pointers->source = from;
	pointers->destination = to;
}

static void prepare_channel(uint16_t channel, uint16_t control) {
	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	for (uint16_t index = 0; index < WORDS; index++) {
		source[index] = 0x1102 + index * 0x1111;
		destination[index] = 0xFFFF;
	}
	configure_channel(channel, (uint32_t) source, (uint32_t) destination, control);
	interrupt_count = 0;
	end_count = 0;
	IRQ_CONTROL(TRIGGER_IRQ) = ITC_IC_IE | (channel_level(channel) << ITC_IC_ILVL_SHIFT) | channel_group(channel);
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

static uint16_t transfer_on_level(uint16_t channel, uint16_t level, uint16_t control) {
	source[0] = 0x5000 + channel;
	destination[0] = 0;
	configure_channel(channel, (uint32_t) source, (uint32_t) destination, control);
	IRQ_CONTROL(TRIGGER_IRQ) = ITC_IC_IE | (level << ITC_IC_ILVL_SHIFT) | channel_group(channel);
	raise_request();
	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	configure_channel(channel, 0, 0, 0);
	return destination[0];
}

static void test_all_channels(void) {
	test_category("Levels and groups");
	for (uint16_t channel = 0; channel < CHANNELS; channel++) {
		uint16_t level = channel_level(channel);
		printf("# channel %u\n", channel);
		test_eq_u32("PLEV=0 serves the level 14 or 15", 0x5000 + channel, transfer_on_level(channel, level, 2));
		test_eq_u32("PLEV=1 serves the level 12 or 13", 0x5000 + channel,
			transfer_on_level(channel, level - 2, (1 << PEC_PECC0__PLEV_SHIFT) | 2));
	}
}

// Both channels write the same word, the last one leaves its value.
static uint16_t last_of_channels_0_and_3(uint16_t trigger_channel, uint16_t second_channel) {
	source[0] = 0;
	source[3] = 3;
	configure_channel(0, (uint32_t) &source[0], (uint32_t) destination, 2);
	configure_channel(3, (uint32_t) &source[3], (uint32_t) destination, 2);
	CORE_PSW &= ~CORE_PSW_IEN;
	IRQ_CONTROL(TRIGGER_IRQ) = ITC_IC_IE | ITC_IC_IR | (14 << ITC_IC_ILVL_SHIFT) | trigger_channel;
	IRQ_CONTROL(SECOND_IRQ) = ITC_IC_IE | ITC_IC_IR | (14 << ITC_IC_ILVL_SHIFT) | second_channel;
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	IRQ_CONTROL(SECOND_IRQ) = 0;
	configure_channel(0, 0, 0, 0);
	configure_channel(3, 0, 0, 0);
	return destination[0];
}

static void test_segment_end(void) {
	test_category("End of a segment");
	*(volatile uint16_t __huge *) SEGMENT_END = 0x1111;
	*(volatile uint16_t __huge *) (SEGMENT_END + 2) = 0x2222;
	*(volatile uint16_t __huge *) SEGMENT_START = 0x3333;
	prepare_channel(0, PEC_PECC0__INC_SRC | 4);
	configure_channel(0, SEGMENT_END, (uint32_t) destination, PEC_PECC0__INC_SRC | 4);
	raise_request();
	raise_request();
	test_eq_u32("the source pointer wraps inside its segment", 0x3333, destination[0]);
}

static void test_end_flag(void) {
	test_category("End of PEC flag");
	IRQ_CONTROL(PEC_EOP_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	PEC_PECISNC = 0;
	prepare_channel(0, PEC_PECC0__EOPINT | 1);
	raise_request();
	test_eq_u32("the flag of the channel is set with C0IE=0", PEC_PECISNC_C0IR, PEC_PECISNC);
	test_eq_u32("C0IE=0 blocks the interrupt", 0, end_count);
	PEC_PECISNC |= PEC_PECISNC_C0IE;
	test_settle();
	test_eq_u32("C0IE=1 does not bring the old end back", 0, end_count);
	PEC_PECISNC = 0;
	IRQ_CONTROL(PEC_EOP_IRQ) = 0;
}

// The core level holds the end of PEC interrupt back until both channels have finished.
static void test_two_ends(void) {
	test_category("Two channels end before one interrupt");
	IRQ_CONTROL(PEC_EOP_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	PEC_PECISNC = PEC_PECISNC_C0IE | PEC_PECISNC_C1IE;
	prepare_channel(0, PEC_PECC0__EOPINT | 1);
	configure_channel(1, (uint32_t) &source[1], (uint32_t) &destination[1], PEC_PECC0__EOPINT | 1);
	CORE_PSW |= 6 << CORE_PSW_ILVL_SHIFT;
	test_settle();
	raise_request();
	IRQ_CONTROL(SECOND_IRQ) = ITC_IC_IE | (channel_level(1) << ITC_IC_ILVL_SHIFT) | channel_group(1) | ITC_IC_IR;
	test_settle();
	test_eq_u32("the channel 0 has copied its word", source[0], destination[0]);
	test_eq_u32("the channel 1 has copied its word", source[1], destination[1]);
	test_eq_u32("the core level holds the interrupt back", 0, end_count);
	CORE_PSW &= ~CORE_PSW_ILVL;
	test_settle();
	test_eq_u32("one interrupt serves both ends", 1, end_count);
	test_eq_u32("the flags show both channels", PEC_PECISNC_C0IR | PEC_PECISNC_C1IR,
		PEC_PECISNC & (PEC_PECISNC_C0IR | PEC_PECISNC_C1IR));
	IRQ_CONTROL(SECOND_IRQ) = 0;
	PEC_PECISNC = 0;
	IRQ_CONTROL(PEC_EOP_IRQ) = 0;
	configure_channel(1, 0, 0, 0);
}

static void test_linked_channels(void) {
	test_category("Linked channels 0 and 1");
	IRQ_CONTROL(PEC_EOP_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	PEC_PECISNC = PEC_PECISNC_C0IE | PEC_PECISNC_C1IE;
	prepare_channel(0, LINKED | 2);
	configure_channel(1, (uint32_t) &source[2], (uint32_t) &destination[2], LINKED | 2);
	raise_request();
	raise_request();
	test_eq_u32("the end of the channel 0 clears its CL", 0, PEC_PECC0_0 & PEC_PECC0__CL);
	test_eq_u32("the end of the channel 0 calls the end of PEC interrupt", 1, end_count);
	raise_request();
	test_eq_u32("the next request goes to the channel 1", source[2], destination[2]);
	raise_request();
	test_eq_u32("the channel 1 finishes its block", source[2], destination[3]);
	test_eq_u32("the end of the channel 1 calls the end of PEC interrupt", 2, end_count);
	test_eq_u32("the source is not interrupted during the blocks", 0, interrupt_count);
	raise_request();
	test_eq_u32("after both blocks the request is an ordinary interrupt", 1, interrupt_count);
	PEC_PECISNC = 0;
	IRQ_CONTROL(PEC_EOP_IRQ) = 0;
	configure_channel(1, 0, 0, 0);
}

static void test_long_count(void) {
	test_category("Long transfer count");
	PEC_PECXC0_(0) = 0x102;
	prepare_channel(0, PEC_PECC0__PT);
	raise_request();
	test_eq_u32("a word is copied with COUNT=0", 0x1102, destination[0]);
	test_eq_u32("the long count decreases", 0x101, PEC_PECXC0_(0));
	test_eq_u32("no interrupt before the last long transfer", 0, interrupt_count);
	PEC_PECXC0_(0) = 1;
	raise_request();
	test_eq_u32("the last long transfer calls the interrupt", 1, interrupt_count);
	PEC_PECC0_(0) = 0;
}

// The transmitter asks the channel 0 for the next byte, the receiver gives its byte to the channel 1.
// The wait must not divide. C166S erratum CR108904: a PEC read of an SFR gives FFFF when it interrupts MUL or DIV
// right after a write of MDL or MDH.
static void test_serial(void) {
	test_category("ASC0 as the source of the requests");
	static const char __huge sent[SERIAL_BYTES] = "PEC-ASC0";
	static volatile char __huge received[SERIAL_BYTES];
	loopback_start(SERIAL_CONTROL, SERIAL_RELOAD, 0);
	receive_end_count = 0;
	transmit_end_count = 0;
	configure_channel(0, (uint32_t) &sent[1], (uint16_t) &ASC0_TXB,
		PEC_PECC0__BWT | PEC_PECC0__INC_SRC | (SERIAL_BYTES - 1));
	configure_channel(1, (uint16_t) &ASC0_RXB, (uint32_t) received,
		PEC_PECC0__BWT | PEC_PECC0__INC_DST | SERIAL_BYTES);
	IRQ_CONTROL(ASC0_TBUF_IRQ) = ITC_IC_IE | (14 << ITC_IC_ILVL_SHIFT);
	IRQ_CONTROL(ASC0_RX_IRQ) = ITC_IC_IE | (14 << ITC_IC_ILVL_SHIFT) | 1;
	stopwatch_t start = stopwatch_get();
	ASC0_TXB = sent[0];
	while ((stopwatch_t) (stopwatch_get() - start) < (SERIAL_BYTES + 2) * SERIAL_CHARACTER_TICKS)
		;
	bool has_overrun = (ASC0_CON & ASC0_CON_OE) != 0;
	IRQ_CONTROL(ASC0_TBUF_IRQ) = 0;
	IRQ_CONTROL(ASC0_RX_IRQ) = 0;
	configure_channel(0, 0, 0, 0);
	configure_channel(1, 0, 0, 0);
	loopback_stop();
	uint16_t matches = 0;
	for (uint16_t index = 0; index < SERIAL_BYTES; index++) {
		if (received[index] == sent[index])
			matches++;
	}
	test_eq_u32("all bytes pass through both channels", SERIAL_BYTES, matches);
	test_check("the channel 1 reads every byte in time", !has_overrun);
	test_eq_u32("the end of the block and the empty buffer after it interrupt", 2, transmit_end_count);
	test_eq_u32("the last received byte calls the receive interrupt", 1, receive_end_count);
}

static void test_idle(void) {
	test_category("Idle mode");
	prepare_channel(0, 4);
	IRQ_CONTROL(SECOND_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	GPT_T4 = -T4_TICKS;
	GPT_T5 = -T5_TICKS;
	stopwatch_t start = stopwatch_get();
	GPT_T4CON = GPT_T4CON_T4R | IDLE_PRESCALER;
	GPT_T5CON = GPT_T5CON_T5R | IDLE_PRESCALER;
	__asm__ volatile("idle" ::: "memory");
	uint32_t elapsed_us = stopwatch_elapsed_us(start);
	GPT_T4CON = 0;
	GPT_T5CON = 0;
	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	IRQ_CONTROL(SECOND_IRQ) = 0;
	printf("# the core slept for %lu us of %lu us\n", elapsed_us, (uint32_t) T5_US);
	test_eq_u32("a transfer runs in IDLE", 0x1102, destination[0]);
	test_check("the core sleeps on until an interrupt", test_in_range(elapsed_us, T5_US * 98UL / 100,
		T5_US * 102UL / 100));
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

static void copy_with_trap(uint32_t from, uint32_t to) {
	trap_flags = 0;
	prepare_channel(0, 1);
	configure_channel(0, from, to, 1);
	raise_request();
}

static void test_odd_address(void) {
	uint16_t saved_address = XBUS_XADRS1_2;
	uint16_t saved_control = XBUS_XBCON1_2;
	XBUS_XADRS1_2 = XBUS_RAM_WINDOW;
	XBUS_XBCON1_2 = XBUS_XBCON1_0;
	irq_set_handler(TRAP_CLASS_B, handle_class_b);
	for (unsigned int index = 0; index < ARRAY_SIZE(ODD_CASES); index++) {
		const struct odd_case *memory = &ODD_CASES[index];
		test_category("Word at an odd address");
		printf("# %s\n", memory->name);
		uint16_t saved = WORD(memory->address);
		WORD(memory->address) = 0x1234;
		copy_with_trap(memory->address + 1, (uint32_t) destination);
		uint16_t read_flags = trap_flags;
		uint16_t read = destination[0];
		WORD(memory->address) = 0x1234;
		copy_with_trap((uint32_t) source, memory->address + 1);
		uint16_t written = WORD(memory->address);
		WORD(memory->address) = saved;
		test_eq_u32("the trap of an odd source", memory->read_trap, read_flags);
		test_eq_u32("the word of an odd source", memory->read, read);
		test_eq_u32("the trap of an odd destination", CORE_TFR_ILLOPA, trap_flags);
		test_eq_u32("the word at an odd destination", memory->written, written);
	}
	XBUS_XBCON1_2 = saved_control;
	XBUS_XADRS1_2 = saved_address;
	test_install_trap_handlers();
}

static uint16_t transfer_byte_to_capture(uint16_t byte) {
	prepare_channel(0, 0);
	source[0] = 0xAB56;
	GPT_CAPREL = 0x1234;
	configure_channel(0, (uint32_t) source, (uint16_t) &GPT_CAPREL + byte, PEC_PECC0__BWT | 2);
	raise_request();
	return GPT_CAPREL;
}

static void test_byte_to_register(void) {
	test_category("Byte transfer to an SFR");
	test_eq_u32("a write of the low byte clears the high byte", 0x0056, transfer_byte_to_capture(0));
	test_eq_u32("a write of the high byte clears the low byte", 0x5600, transfer_byte_to_capture(1));
}

// Returns the clocks of TIMED_REQUESTS transfers.
static uint16_t measure_transfers(uint32_t from, uint32_t to) {
	prepare_channel(0, 0);
	configure_channel(0, from, to, PEC_PECC0__COUNT);
	GPT_T6CON = T6_FASTEST;
	uint16_t with_transfers = time_requests();
	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	uint16_t without_transfers = time_requests();
	stopwatch_init();
	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	return (with_transfers - without_transfers) * T6_CLOCKS;
}

// The difference of two readings of T6 can be one tick off.
static void check_cost(const char *name, uint16_t transfer_clocks, uint32_t from, uint32_t to) {
	uint16_t expected = transfer_clocks * TIMED_REQUESTS;
	uint16_t clocks = measure_transfers(from, to);
	printf("# %u clocks for %u transfers\n", clocks, TIMED_REQUESTS);
	test_check(name, test_in_range(clocks, expected - T6_CLOCKS, expected + T6_CLOCKS));
}

static void test_cost(void) {
	test_category("Clocks that a transfer takes from the core");
	uint32_t sram = (uint32_t) source;
	uint32_t capture = (uint16_t) &GPT_CAPREL;
	check_cost("internal RAM to internal RAM", 2, INTERNAL_RAM, INTERNAL_RAM + 2);
	check_cost("on-chip SRAM to internal RAM", 2, sram, INTERNAL_RAM);
	check_cost("SFR to internal RAM", 2, capture, INTERNAL_RAM);
	// Most of this time is the bus cycle of the read, which QEMU does not count.
	if (test_is_qemu()) {
		test_skip("external RAM to internal RAM", "QEMU does not count bus cycles");
	} else {
		check_cost("external RAM to internal RAM", 6, EXTERNAL_RAM, INTERNAL_RAM);
	}
}

int main(void) {
	test_start("Peripheral event controller");
	GPT_T4CON = 0;
	GPT_T5CON = 0;
	irq_set_handler(TRIGGER_IRQ, handle_trigger);
	irq_set_handler(PEC_EOP_IRQ, handle_end);
	irq_set_handler(SECOND_IRQ, handle_second);
	irq_set_handler(ASC0_TBUF_IRQ, handle_transmit_end);
	irq_set_handler(ASC0_RX_IRQ, handle_receive_end);
	CORE_PSW |= CORE_PSW_IEN;

	test_category("Channels");
	for (uint16_t channel = 0; channel < 2 * PEC_CHANNELS_PER_LEVEL; channel++)
		test_channel(channel);
	test_all_channels();
	test_category("Arbitration");
	test_eq_u32("the channel 3 goes before the channel 0", 0, last_of_channels_0_and_3(0, 3));
	test_eq_u32("the source of the request does not matter", 0, last_of_channels_0_and_3(3, 0));
	test_increment();
	test_segment_end();
	test_count();
	test_end_flag();
	test_two_ends();
	test_linked_channels();
	test_long_count();
	test_odd_address();
	test_byte_to_register();
	test_cost();
	test_core_level();
	test_serial();
	test_idle();

	IRQ_CONTROL(TRIGGER_IRQ) = 0;
	PEC_PECC0_0 = 0;
	CORE_PSW &= ~CORE_PSW_IEN;
	return test_finish();
}
