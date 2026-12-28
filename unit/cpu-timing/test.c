#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

#define T6_FASTEST (GPT_T6CON_BPS2_DIV2 | GPT_T6CON_T6R)
#define T6_CLOCKS 2
#define TOLERANCE_HUNDREDTHS 15
#define XBUS_RAM_WINDOW 0x0E82
#define MEMORIES 4
#define SRAM_START 0x10800
#define SRAM_CODE 0x40000
#define SRAM_LAST_PAGE 0x4FF00
#define SRAM_END 0x50000
#define SHORT_BUS_CYCLE 4
#define LONG_BUS_CYCLE 8
#define NO_BUS_TIMING "QEMU does not count bus cycles"
#define KERNEL(name) kernel_ ## name, kernel_ ## name ## _end

struct memory {
	const char *name;
	uint32_t address;
};

struct timing_case {
	const char *name;
	void (*kernel)(void);
	void (*kernel_end)(void);
	uint16_t clocks[MEMORIES];
};

struct bus_case {
	const char *name;
	uint16_t cleared;
	uint16_t set;
	uint16_t cycle_clocks;
};

struct entry_case {
	const char *name;
	uint32_t (*enter)(void);
	uint16_t entry_clocks;
	uint16_t total_clocks;
};

struct entry_time {
	uint16_t entry_clocks;
	uint16_t total_clocks;
};

uint32_t enter_interrupt(void);
uint32_t enter_trap(void);
uint32_t enter_overflow(void);
void handle_entry(void);
void handle_overflow_entry(void);
void kernel_empty(void);
void kernel_empty_end(void);
void kernel_nop(void);
void kernel_nop_end(void);
void kernel_add_registers(void);
void kernel_add_registers_end(void);
void kernel_load_constant(void);
void kernel_load_constant_end(void);
void kernel_load_indexed(void);
void kernel_load_indexed_end(void);
void kernel_read_internal(void);
void kernel_read_internal_end(void);
void kernel_read_sfr(void);
void kernel_read_sfr_end(void);
void kernel_read_external(void);
void kernel_read_external_end(void);
void kernel_write_external(void);
void kernel_write_external_end(void);
void kernel_multiply(void);
void kernel_multiply_end(void);
void kernel_divide(void);
void kernel_divide_end(void);
void kernel_jump_taken(void);
void kernel_jump_taken_end(void);
void kernel_jump_not_taken(void);
void kernel_jump_not_taken_end(void);
void kernel_bit_jump_taken(void);
void kernel_bit_jump_taken_end(void);
void kernel_bit_jump_not_taken(void);
void kernel_bit_jump_not_taken_end(void);
void kernel_call_return(void);
void kernel_call_return_end(void);

// The test itself runs from the on-chip SRAM on the 32-bit local memory bus.
static const struct memory MEMORY_CASES[MEMORIES] = {
	{ "on-chip SRAM", SRAM_CODE },
	{ "external RAM", 0x60000 },
	{ "X-Bus RAM", 0xE800 },
	{ "internal RAM", 0xF700 },
};

static const struct timing_case TIMING_CASES[] = {
	{ "NOP", KERNEL(nop), { 2, 4, 2, 2 } },
	{ "ADD Rn, Rm", KERNEL(add_registers), { 2, 4, 2, 3 } },
	{ "MOV Rn, #data16", KERNEL(load_constant), { 2, 8, 4, 4 } },
	{ "MOV Rn, [Rm+#data16]", KERNEL(load_indexed), { 4, 8, 4, 5 } },
	{ "MOV Rn, [Rm] from the internal RAM", KERNEL(read_internal), { 2, 4, 2, 3 } },
	{ "MOV Rn, mem from an SFR", KERNEL(read_sfr), { 2, 8, 4, 4 } },
	{ "MOV Rn, [Rm] from the external RAM", KERNEL(read_external), { 6, 8, 6, 7 } },
	{ "MULU", KERNEL(multiply), { 10, 14, 10, 12 } },
	{ "DIVU", KERNEL(divide), { 20, 24, 20, 22 } },
	{ "JMPR, taken", KERNEL(jump_taken), { 4, 12, 6, 8 } },
	{ "JMPR, not taken", KERNEL(jump_not_taken), { 2, 4, 2, 2 } },
	{ "JB, taken", KERNEL(bit_jump_taken), { 6, 20, 10, 13 } },
	{ "JB, not taken", KERNEL(bit_jump_not_taken), { 2, 8, 4, 5 } },
	{ "CALLR and RET", KERNEL(call_return), { 8, 24, 12, 17 } },
};

// A bus cycle takes 2 clocks, the wait states of MCTC, one clock without MTTC and one with ALECTL.
static const struct bus_case BUS_CASES[] = {
	{ "2 wait states", 0, 0, 4 },
	{ "6 wait states", EBU_BUSCON1__MCTC, 9 << EBU_BUSCON1__MCTC_SHIFT, 8 },
	{ "15 wait states", EBU_BUSCON1__MCTC, 0, 17 },
	{ "read/write delay", EBU_BUSCON1__RWDC, 0, 4 },
	{ "tristate wait state", EBU_BUSCON1__MTTC, 0, 5 },
	{ "lengthened ALE", 0, EBU_BUSCON1__ALECTL, 5 },
};

// Without the bus cycles, which read the vector from the external RAM.
static const struct entry_case ENTRY_CASES[] = {
	{ "interrupt", enter_interrupt, 16, 40 },
	{ "TRAP", enter_trap, 6, 38 },
	{ "class A trap", enter_overflow, 12, 42 },
};

static uint32_t run_kernel(uint32_t address, void (*kernel)(void), void (*kernel_end)(void)) {
	uint32_t size = (uint32_t) kernel_end - (uint32_t) kernel;
	volatile uint16_t __huge *from = (volatile uint16_t __huge *) (uint32_t) kernel;
	volatile uint16_t __huge *to = (volatile uint16_t __huge *) address;
	for (uint16_t index = 0; index < size / 2; index++)
		to[index] = from[index];
	void (*copy)(void) = (void (*)(void)) address;

	GPT_T6CON = T6_FASTEST;
	uint16_t start = GPT_T6;
	copy();
	uint16_t ticks = GPT_T6 - start;
	stopwatch_init();
	return (uint32_t) ticks * T6_CLOCKS;
}

static uint32_t measure_hundredths(uint32_t address, void (*kernel)(void), void (*kernel_end)(void)) {
	uint32_t overhead = run_kernel(address, KERNEL(empty));
	uint32_t clocks = run_kernel(address, kernel, kernel_end);
	return (clocks - overhead) * 100 / (KERNEL_REPEATS * KERNEL_LOOPS);
}

static bool is_close(uint32_t hundredths, uint16_t clocks) {
	uint32_t expected = clocks * 100UL;
	return test_in_range(hundredths, expected - TOLERANCE_HUNDREDTHS, expected + TOLERANCE_HUNDREDTHS);
}

static void test_instructions(const struct memory *memory, uint16_t column) {
	test_category(memory->name);
	// QEMU counts only the clocks of the instructions. Counting the bus cycles of every fetch would slow down all code,
	// so only the on-chip SRAM, which adds no clocks, has the right times there.
	if (test_is_qemu() && memory->address != SRAM_CODE) {
		test_skip(memory->name, NO_BUS_TIMING);
		return;
	}
	for (unsigned int index = 0; index < ARRAY_SIZE(TIMING_CASES); index++) {
		const struct timing_case *timing = &TIMING_CASES[index];
		// The read itself takes a bus cycle, which QEMU does not count.
		if (test_is_qemu() && timing->kernel == kernel_read_external) {
			test_skip(timing->name, NO_BUS_TIMING);
			continue;
		}
		uint32_t hundredths = measure_hundredths(memory->address, timing->kernel, timing->kernel_end);
		uint16_t expected = timing->clocks[column];
		if (!test_check(timing->name, is_close(hundredths, expected)))
			printf("# %lu.%02lu clocks, expected %u\n", hundredths / 100, hundredths % 100, expected);
	}
}

static void test_local_memory_limits(void) {
	test_category("Limits of the on-chip SRAM");
	test_check("the SRAM starts after the boot ROM", is_close(measure_hundredths(SRAM_START, KERNEL(nop)), 2));
	test_check("the SRAM lasts to the end of the segment 4", is_close(measure_hundredths(SRAM_LAST_PAGE, KERNEL(nop)), 2));
	// The test finds the external RAM by its slower fetches, and in QEMU all memories are equally fast.
	if (test_is_qemu()) {
		test_skip("the segment 5 is external", NO_BUS_TIMING);
	} else {
		test_check("the segment 5 is external", is_close(measure_hundredths(SRAM_END, KERNEL(nop)), 4));
	}
}

static void test_external_bus(void) {
	test_category("External bus");
	// BUSCON changes only the length of the bus cycles, which QEMU does not count.
	if (test_is_qemu()) {
		test_skip("bus cycles", NO_BUS_TIMING);
		return;
	}
	uint16_t saved = EBU_BUSCON1_0;
	for (unsigned int index = 0; index < ARRAY_SIZE(BUS_CASES); index++) {
		const struct bus_case *bus = &BUS_CASES[index];
		EBU_BUSCON1_0 = (saved & ~bus->cleared) | bus->set;
		uint32_t fetch = measure_hundredths(MEMORY_CASES[1].address, KERNEL(nop));
		uint32_t read = measure_hundredths(MEMORY_CASES[0].address, KERNEL(read_external));
		uint32_t write = measure_hundredths(MEMORY_CASES[0].address, KERNEL(write_external));
		EBU_BUSCON1_0 = saved;
		printf("# %s: fetch %lu, read %lu, write %lu hundredths of a clock\n", bus->name, fetch, read, write);
		uint32_t cycle = bus->cycle_clocks * 100UL;
		test_check("a word of code takes one bus cycle", is_close(fetch, bus->cycle_clocks));
		test_check("a read adds one bus cycle to its instruction", is_close(read, bus->cycle_clocks + 2));
		test_check("writes in a row follow at the rate of the bus", test_in_range(write, cycle, cycle + 50));
	}
}

static struct entry_time measure_entry(const struct entry_case *entry, uint16_t wait_states) {
	uint16_t saved = EBU_BUSCON1_0;
	EBU_BUSCON1_0 = (saved & ~EBU_BUSCON1__MCTC) | ((15 - wait_states) << EBU_BUSCON1__MCTC_SHIFT);
	GPT_T6CON = T6_FASTEST;
	uint32_t ticks = entry->enter();
	stopwatch_init();
	EBU_BUSCON1_0 = saved;
	return (struct entry_time) { (uint16_t) ticks * T6_CLOCKS, (uint16_t) (ticks >> 16) * T6_CLOCKS };
}

static uint16_t remove_bus_cycles(uint16_t with_short_cycles, uint16_t with_long_cycles) {
	int cycles = (int) (with_long_cycles - with_short_cycles) / (LONG_BUS_CYCLE - SHORT_BUS_CYCLE);
	return with_short_cycles - cycles * SHORT_BUS_CYCLE;
}

static void test_entries(void) {
	test_category("Entry to a service and return");
	irq_set_handler(GPT_T4_IRQ, handle_entry);
	irq_set_handler(TEST_TRAP, handle_entry);
	irq_set_handler(TRAP_STACK_OVERFLOW, handle_overflow_entry);
	IRQ_CONTROL(GPT_T4_IRQ) = ITC_IC_IE | (5 << ITC_IC_ILVL_SHIFT);
	CORE_PSW |= CORE_PSW_IEN;
	test_settle();
	for (unsigned int index = 0; index < ARRAY_SIZE(ENTRY_CASES); index++) {
		const struct entry_case *entry = &ENTRY_CASES[index];
		struct entry_time with_short = measure_entry(entry, SHORT_BUS_CYCLE - 2);
		struct entry_time with_long = measure_entry(entry, LONG_BUS_CYCLE - 2);
		printf("# %s: entry %u and %u clocks, total %u and %u\n", entry->name, with_short.entry_clocks,
			with_long.entry_clocks, with_short.total_clocks, with_long.total_clocks);
		// The total agrees in QEMU, but the handler starts 2 clocks later there. The phone probably runs a part of the
		// entry during the bus cycles that read the vector, and QEMU does not count these cycles.
		if (test_is_qemu()) {
			test_skip(entry->name, NO_BUS_TIMING);
		} else {
			test_eq_u32(entry->name, entry->entry_clocks,
				remove_bus_cycles(with_short.entry_clocks, with_long.entry_clocks));
		}
		// The difference of two readings of T6 can be one tick off.
		uint16_t total = remove_bus_cycles(with_short.total_clocks, with_long.total_clocks);
		test_check("with the return",
			test_in_range(total, entry->total_clocks - T6_CLOCKS, entry->total_clocks + T6_CLOCKS));
	}
	CORE_PSW &= ~CORE_PSW_IEN;
	test_settle();
	IRQ_CONTROL(GPT_T4_IRQ) = 0;
	test_install_trap_handlers();
}

int main(void) {
	test_start("Instruction timing");
	uint16_t saved_address = XBUS_XADRS1_2;
	uint16_t saved_control = XBUS_XBCON1_2;
	XBUS_XADRS1_2 = XBUS_RAM_WINDOW;
	XBUS_XBCON1_2 = XBUS_XBCON1_0;
	for (uint16_t index = 0; index < MEMORIES; index++)
		test_instructions(&MEMORY_CASES[index], index);
	XBUS_XBCON1_2 = saved_control;
	XBUS_XADRS1_2 = saved_address;
	test_local_memory_limits();
	test_external_bus();
	test_entries();
	return test_finish();
}
