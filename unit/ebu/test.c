#include "printf.h"
#include "test.h"

#define MODULES_ADDRESS 0xEF00
#define FREE_ADDRESS 0xEE00
#define SCCU_ID_OFFSET ((uint16_t) &SCCU_ID - MODULES_ADDRESS)
#define EXTERNAL_BUS_ADDRESS 0x400000UL
#define RAM_ADDRESS 0x100000UL
#define READS 256
#define WINDOW_4K 0x1000
#define SLOW_BUS (EBU_BUSCON0_BUSACT | EBU_BUSCON0_BTYP_DEMUX_16BIT)
#define FAST_BUS (SLOW_BUS | EBU_BUSCON0_MCTC)

static uint16_t xbus_window(uint16_t address, uint16_t size_code) {
	return ((address >> 8) << XBUS_XADRS1__RGSAD_SHIFT) | size_code;
}

static void test_xbus_windows(void) {
	test_category("X-Bus window");
	uint16_t saved_address = XBUS_XADRS1_0;
	uint16_t saved_control = XBUS_XBCON1_0;
	uint16_t id = SCCU_ID;

	XBUS_XBCON1_0 = saved_control & ~XBUS_XBCON1__BUSACT;
	SCCU_ID = 0x1234;
	MMIO16(FREE_ADDRESS + SCCU_ID_OFFSET) = 0x5678;
	uint16_t disabled = SCCU_ID;
	XBUS_XBCON1_0 = saved_control;
	uint16_t enabled = SCCU_ID;

	XBUS_XADRS1_0 = xbus_window(FREE_ADDRESS, 0);
	uint16_t moved = MMIO16(FREE_ADDRESS + SCCU_ID_OFFSET);
	uint16_t left = SCCU_ID;

	XBUS_XADRS1_0 = xbus_window(FREE_ADDRESS, 1);
	uint16_t first_copy = MMIO16(FREE_ADDRESS + SCCU_ID_OFFSET);
	uint16_t second_copy = SCCU_ID;
	XBUS_XADRS1_0 = saved_address;

	test_eq_u32("an inactive window shows the external RAM", 0x1234, disabled);
	test_eq_u32("an active window covers the RAM", id, enabled);
	test_eq_u32("the modules move with the window", id, moved);
	test_eq_u32("the old place shows the RAM", 0x1234, left);
	test_eq_u32("a window of 512 bytes shows the modules", id, first_copy);
	test_eq_u32("a window of 512 bytes repeats the modules", id, second_copy);
}

static uint32_t measure_reads_ticks(uint32_t address) {
	volatile uint16_t __huge *memory = (volatile uint16_t __huge *) address;
	stopwatch_t start = stopwatch_get();
	for (uint16_t index = 0; index < READS; index++)
		(void) *memory;
	return (stopwatch_t) (stopwatch_get() - start);
}

static uint32_t measure_bus_ticks(uint16_t control) {
	uint16_t saved = EBU_BUSCON0;
	EBU_BUSCON0 = control;
	uint32_t ticks = measure_reads_ticks(EXTERNAL_BUS_ADDRESS);
	EBU_BUSCON0 = saved;
	return ticks;
}

static void test_wait_states(void) {
	test_category("Wait states of BUSCON0");
	uint32_t slow = measure_bus_ticks(SLOW_BUS);
	uint32_t middle = measure_bus_ticks(SLOW_BUS | 8);
	uint32_t fast = measure_bus_ticks(FAST_BUS);
	uint32_t byte_wide = measure_bus_ticks(EBU_BUSCON0_BUSACT | EBU_BUSCON0_BTYP_DEMUX_8BIT);
	uint32_t slow_clocks = (slow - fast) * STOPWATCH_DIVIDER / READS;
	uint32_t middle_clocks = (middle - fast) * STOPWATCH_DIVIDER / READS;
	uint32_t byte_clocks = (byte_wide - slow) * STOPWATCH_DIVIDER / READS;
	printf("# extra clocks of a read: MCTC=0 %lu, MCTC=8 %lu, 8-bit bus %lu\n", slow_clocks, middle_clocks,
		byte_clocks);
	test_check("MCTC=0 adds 15 clocks to MCTC=15", test_in_range(slow_clocks, 14, 16));
	test_check("MCTC=8 adds 7 clocks to MCTC=15", test_in_range(middle_clocks, 6, 8));
	test_check("the 8-bit bus adds a second cycle of 18 clocks", test_in_range(byte_clocks, 17, 19));
}

static uint16_t bus_window(uint32_t address, uint16_t size_code) {
	return ((uint16_t) (address >> 12) << EBU_ADDRSEL1__RGSAD_SHIFT) | size_code;
}

// The windows 3 and 4 and the bus around them have different wait states, so the time of a read tells which one is hit.
static void test_bus_windows(void) {
	test_category("Windows of ADDRSEL");
	uint16_t saved = EBU_BUSCON0;
	EBU_BUSCON0 = FAST_BUS;
	uint32_t fast = measure_reads_ticks(EXTERNAL_BUS_ADDRESS);
	EBU_ADDRSEL1_2 = bus_window(EXTERNAL_BUS_ADDRESS, 0);
	EBU_BUSCON1_2 = SLOW_BUS;
	uint32_t limit = fast + READS * 8UL / STOPWATCH_DIVIDER;
	bool is_first_hit = measure_reads_ticks(EXTERNAL_BUS_ADDRESS) > limit;
	bool is_last_hit = measure_reads_ticks(EXTERNAL_BUS_ADDRESS + WINDOW_4K - 2) > limit;
	bool is_next_hit = measure_reads_ticks(EXTERNAL_BUS_ADDRESS + WINDOW_4K) > limit;
	EBU_ADDRSEL1_2 = bus_window(EXTERNAL_BUS_ADDRESS, 1);
	bool is_larger_hit = measure_reads_ticks(EXTERNAL_BUS_ADDRESS + WINDOW_4K) > limit;

	EBU_ADDRSEL1_3 = bus_window(EXTERNAL_BUS_ADDRESS, 0);
	EBU_BUSCON1_3 = FAST_BUS;
	bool is_covered = measure_reads_ticks(EXTERNAL_BUS_ADDRESS) <= limit;
	EBU_BUSCON1_3 = 0;
	bool is_uncovered = measure_reads_ticks(EXTERNAL_BUS_ADDRESS) > limit;
	EBU_BUSCON1_2 = 0;
	bool is_inactive = measure_reads_ticks(EXTERNAL_BUS_ADDRESS) <= limit;
	EBU_ADDRSEL1_2 = 0;
	EBU_ADDRSEL1_3 = 0;
	EBU_BUSCON0 = saved;

	test_check("the window 3 covers its first word", is_first_hit);
	test_check("a window of 4 KiB covers its last word", is_last_hit);
	test_check("a window of 4 KiB ends after 4 KiB", !is_next_hit);
	test_check("a window of 8 KiB covers the next 4 KiB", is_larger_hit);
	test_check("the window 4 wins over the window 3", is_covered);
	test_check("BUSACT=0 disables the window 4", is_uncovered);
	test_check("BUSACT=0 disables the window 3", is_inactive);
}

// The RAM is in the window 1, the window 2 covers a part of it that the test does not use.
static void test_ram_window_priority(void) {
	test_category("Window 2 over the window 1");
	uint32_t ram = measure_reads_ticks(RAM_ADDRESS);
	uint32_t limit = ram + READS * 8UL / STOPWATCH_DIVIDER;
	EBU_ADDRSEL1_1 = bus_window(RAM_ADDRESS, 0);
	EBU_BUSCON1_1 = SLOW_BUS;
	bool is_covered = measure_reads_ticks(RAM_ADDRESS) > limit;
	bool is_next_covered = measure_reads_ticks(RAM_ADDRESS + WINDOW_4K) > limit;
	EBU_BUSCON1_1 = 0;
	EBU_ADDRSEL1_1 = 0;
	bool is_uncovered = measure_reads_ticks(RAM_ADDRESS) <= limit;
	test_check("the window 2 wins over the window 1", is_covered);
	test_check("the window 1 keeps the addresses around it", !is_next_covered);
	test_check("BUSACT=0 gives the addresses back", is_uncovered);
}

int main(void) {
	test_start("External bus and X-Bus");
	test_xbus_windows();
	test_wait_states();
	test_bus_windows();
	if (EBU_BUSCON1_1 & EBU_BUSCON1__BUSACT) {
		test_skip("window 2 over the window 1", "the RAM of this board is in the window 2");
	} else {
		test_ram_window_priority();
	}
	return test_finish();
}
