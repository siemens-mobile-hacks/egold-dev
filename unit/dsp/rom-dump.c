#include "dsp/dsp-hw.h"
#include "printf.h"
#include "test.h"

#define RECORD_WORDS 16
#define FNV_OFFSET_BASIS 0x811C9DC5UL
#define FNV_PRIME 0x01000193UL
#define PROGRAM_ROM_HASH 0xBED3F1CFUL
#define DATA_ROM_HASH 0xDB7585BBUL

static uint8_t get_word_sum(uint16_t word) {
	return (word >> 8) + word;
}

// Prints the words as Intel HEX records with byte offsets from the start of the ROM.
// Returns their word-wise FNV-1a hash.
static uint32_t dump_rom(enum dsp_command command, uint16_t base, uint32_t size) {
	uint16_t words[RECORD_WORDS];
	uint32_t hash = FNV_OFFSET_BASIS;
	for (uint32_t index = 0; index < size; index += RECORD_WORDS) {
		if (!dsp_hw_read(command, base + index, words, RECORD_WORDS))
			return 0;
		uint32_t address = index * 2;
		if ((uint16_t) address == 0) {
			uint16_t segment = address >> 16;
			printf(":02000004%04X%02X\n", segment, (uint8_t) -(2 + 4 + get_word_sum(segment)));
		}
		uint8_t sum = RECORD_WORDS * 2 + get_word_sum(address);
		printf(":%02X%04X00", RECORD_WORDS * 2, (uint16_t) address);
		for (uint16_t i = 0; i < RECORD_WORDS; i++) {
			printf("%02X%02X", (uint8_t) words[i], words[i] >> 8);
			sum += get_word_sum(words[i]);
			hash = (hash ^ words[i]) * FNV_PRIME;
		}
		printf("%02X\n", (uint8_t) -sum);
		test_watchdog_reset();
	}
	printf(":00000001FF\n");
	return hash;
}

int main(void) {
	test_start("DSP Mask ROM dump");
	if (!dsp_hw_reset())
		return test_finish();

	test_category("Program ROM");
	uint32_t program_hash = dump_rom(DSP_COMMAND_PREAD, TEAK_PROM_FIXED_BASE, TEAK_PROM_FIXED_SIZE);
	test_category("Data ROM");
	uint32_t data_hash = dump_rom(DSP_COMMAND_DREAD, TEAK_DROM_FIXED_BASE, TEAK_DROM_FIXED_SIZE);

	printf("# Word-wise FNV-1a: %08lX, %08lX\n", program_hash, data_hash);
	test_eq_u32("the hash matches the program ROM 1203", PROGRAM_ROM_HASH, program_hash);
	test_eq_u32("the hash matches the data ROM 1203", DATA_ROM_HASH, data_hash);
	return test_finish();
}
