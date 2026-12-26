#include "printf.h"
#include "test.h"

#define ROM_ADDRESS 0x010000UL
#define ROM_WORDS 0x400
#define RECORD_WORDS 8
#define FNV_OFFSET_BASIS 0x811C9DC5UL
#define FNV_PRIME 0x01000193UL
#define PMB7850_ROM_HASH 0xE7D1CB61UL

static uint32_t dump_rom(void) {
	const volatile uint16_t __huge *rom = (const volatile uint16_t __huge *) ROM_ADDRESS;
	uint32_t hash = FNV_OFFSET_BASIS;
	for (uint16_t index = 0; index < ROM_WORDS; index += RECORD_WORDS) {
		uint16_t offset = index * 2;
		uint8_t sum = RECORD_WORDS * 2 + (offset >> 8) + offset;
		printf(":%02X%04X00", RECORD_WORDS * 2, offset);
		for (uint16_t word = 0; word < RECORD_WORDS; word++) {
			uint16_t value = rom[index + word];
			uint8_t low = value;
			uint8_t high = value >> 8;
			printf("%02X%02X", low, high);
			sum += low + high;
			hash = (hash ^ value) * FNV_PRIME;
		}
		printf("%02X\n", (uint8_t) -sum);
		test_watchdog_reset();
	}
	printf(":00000001FF\n");
	return hash;
}

int main(void) {
	test_start("Boot ROM dump");
	uint32_t hash = dump_rom();
	printf("# Word-wise FNV-1a: %08lX\n", hash);
	test_eq_u32("the hash matches the PMB7850 boot ROM", PMB7850_ROM_HASH, hash);
	return test_finish();
}
