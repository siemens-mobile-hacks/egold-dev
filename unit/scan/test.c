#include "irq.h"
#include "printf.h"
#include "test.h"

#define WORDS_PER_LINE 16
#define LINE_SIZE (WORDS_PER_LINE * 2)

struct region {
	const char *name;
	uint16_t start;
	uint16_t size;
};

struct window {
	struct region region;
	unsigned int index;
	uint16_t address_select;
};

static const struct region CORE_REGIONS[] = {
	{ "ESFR area", 0xF000, 0x200 },
	{ "SFR area", 0xFE00, 0x200 },
};

// Every window selects its own modules, so the numbers are the same as in the Siemens C60 firmware.
// The boot ROM has already enabled the window 0.
static const struct window WINDOWS[] = {
	{ { "X-Bus window 0", 0xEF00, 0x100 }, 0, 0x0EF0 },
	{ { "X-Bus window 3", 0xEC00, 0x200 }, 3, 0x0EC1 },
	{ { "X-Bus window 2", 0xE800, 0x400 }, 2, 0x0E82 },
	{ { "X-Bus window 1", 0xE000, 0x800 }, 1, 0x0E03 },
};

static uint16_t first_values[0x400];

static bool has_read_side_effect(uint16_t address) {
	return address == (uint16_t) &ASC0_RBUF;
}

// Every value is sent before the next read: after a hang the last line shows the address.
static void dump_region(const struct region *region) {
	test_category(region->name);
	for (uint16_t offset = 0; offset < region->size; offset += 2) {
		uint16_t address = region->start + offset;
		if (offset % LINE_SIZE == 0) {
			printf("# %04X:", address);
			test_watchdog_reset();
		}
		if (has_read_side_effect(address)) {
			printf(" ----");
		} else {
			first_values[offset / 2] = MMIO16(address);
			printf(" %04X", first_values[offset / 2]);
		}
		if (offset % LINE_SIZE == LINE_SIZE - 2)
			printf("\n");
	}

	printf("# changed:");
	for (uint16_t offset = 0; offset < region->size; offset += 2) {
		uint16_t address = region->start + offset;
		if (has_read_side_effect(address))
			continue;
		uint16_t value = MMIO16(address);
		if (value != first_values[offset / 2])
			printf(" %04X=%04X", address, value);
	}
	printf("\n");
}

int main(void) {
	test_start("Register scan");
	for (unsigned int index = 0; index < ARRAY_SIZE(CORE_REGIONS); index++)
		dump_region(&CORE_REGIONS[index]);

	uint16_t bus_control = XBUS_XBCON1_0;
	for (unsigned int index = 0; index < ARRAY_SIZE(WINDOWS); index++) {
		XBUS_XADRS1_(WINDOWS[index].index) = WINDOWS[index].address_select;
		XBUS_XBCON1_(WINDOWS[index].index) = bus_control;
		dump_region(&WINDOWS[index].region);
	}

	test_category("Identification");
	test_eq_u32("core number", 0x0400, CORE_CPUID & CORE_CPUID_NUMBER);
	test_eq_u32("SCU module number", 0x6100, SCU_ID & SCU_ID_NUMBER);
	test_eq_u32("manufacturer", 0x1820, SCU_IDMANUF & SCU_IDMANUF_MANUF);
	test_eq_u32("chip number", 0x0400, SCU_IDCHIP & SCU_IDCHIP_CHIPID);
	test_eq_u32("CGU module number", 0xAE00, CGU_ID & CGU_ID_NUMBER);
	test_eq_u32("ASC0 module number", 0x4400, ASC0_ID & ASC0_ID_NUMBER);
	test_eq_u32("ASC1 module number", 0x4400, ASC1_ID & ASC1_ID_NUMBER);
	test_eq_u32("SSC module number", 0x4500, SSC_ID & SSC_ID_NUMBER);
	test_eq_u32("CAPCOM1 module number", 0x5000, CAPCOM1_ID & CAPCOM1_ID_NUMBER);
	test_eq_u32("CAPCOM2 module number", 0x5000, CAPCOM2_ID & CAPCOM2_ID_NUMBER);
	test_eq_u32("KEYPAD module number", 0xA800, KEYPAD_ID & KEYPAD_ID_NUMBER);
	test_eq_u32("SCCU module number", 0xAC00, SCCU_ID & SCCU_ID_NUMBER);
	test_eq_u32("TPU module number", 0xAF00, TPU_ID & TPU_ID_NUMBER);
	return test_finish();
}
