#include "test.h"

#define MODULES_ADDRESS 0xEF00
#define FREE_ADDRESS 0xEE00
#define SCCU_ID_OFFSET ((uint16_t) &SCCU_ID - MODULES_ADDRESS)
#define RAM_ADDRESS 0x100000UL
#define WINDOW_4K 0x1000
#define SIZE_4K 0
#define SIZE_8K 1
#define BUS_CONTROL (EBU_BUSCON1__BUSACT | EBU_BUSCON1__BTYP_DEMUX_16BIT)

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

static uint16_t bus_window(uint32_t address, uint16_t size_code) {
	return ((uint16_t) (address >> 12) << EBU_ADDRSEL1__RGSAD_SHIFT) | size_code;
}

// The RAM is in the window 1. A write that hits the window 2 does not reach it, because nothing is connected there.
static bool is_ram_covered(uint32_t address, uint16_t size_code, uint16_t control) {
	volatile uint16_t __huge *word = (volatile uint16_t __huge *) address;
	*word = 0x1234;
	EBU_ADDRSEL1_1 = bus_window(RAM_ADDRESS, size_code);
	EBU_BUSCON1_1 = control;
	*word = 0x5678;
	EBU_BUSCON1_1 = 0;
	return *word == 0x1234;
}

static void test_bus_windows(void) {
	test_category("Window 2 over the window 1");
	bool is_first_covered = is_ram_covered(RAM_ADDRESS, SIZE_4K, BUS_CONTROL);
	bool is_last_covered = is_ram_covered(RAM_ADDRESS + WINDOW_4K - 2, SIZE_4K, BUS_CONTROL);
	bool is_next_covered = is_ram_covered(RAM_ADDRESS + WINDOW_4K, SIZE_4K, BUS_CONTROL);
	bool is_larger_covered = is_ram_covered(RAM_ADDRESS + WINDOW_4K, SIZE_8K, BUS_CONTROL);
	bool is_inactive_covered = is_ram_covered(RAM_ADDRESS, SIZE_4K, BUS_CONTROL & ~EBU_BUSCON1__BUSACT);
	EBU_ADDRSEL1_1 = 0;

	test_check("the window 2 wins over the window 1", is_first_covered);
	test_check("a window of 4 KiB covers its last word", is_last_covered);
	test_check("a window of 4 KiB ends after 4 KiB", !is_next_covered);
	test_check("a window of 8 KiB covers the next 4 KiB", is_larger_covered);
	test_check("BUSACT=0 disables the window", !is_inactive_covered);
}

int main(void) {
	test_start("External bus and X-Bus");
	test_xbus_windows();
	if (EBU_BUSCON1_1 & EBU_BUSCON1__BUSACT) {
		test_skip("window 2 over the window 1", "the RAM of this board is in the window 2");
	} else {
		test_bus_windows();
	}
	return test_finish();
}
