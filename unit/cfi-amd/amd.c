#include "amd.h"
#include "printf.h"

#define BUS_CONTROL (EBU_BUSCON0_BUSACT | EBU_BUSCON0_BTYP_DEMUX_16BIT)
#define COMMAND_SET_AMD 0x0002
#define BLANK_SERVE_MASK 0x3FF
#define ERASE_TIMER_TIMEOUT_US 1000
#define WATCHDOG_RESERVE_MS 1000

enum cfi_word {
	CFI_QUERY_STRING = 0x10,
	CFI_COMMAND_SET = 0x13,
	CFI_WORD_PROGRAM_TYPICAL = 0x1F,
	CFI_BUFFER_PROGRAM_TYPICAL = 0x20,
	CFI_ERASE_TYPICAL = 0x21,
	CFI_WORD_PROGRAM_MAX = 0x23,
	CFI_BUFFER_PROGRAM_MAX = 0x24,
	CFI_ERASE_MAX = 0x25,
	CFI_BUFFER_SIZE = 0x2A,
	CFI_SECTOR_SIZE = 0x2F,
};

static uint16_t read_word(uint16_t offset) {
	return FLASH_WORD(FLASH_BASE + (uint32_t) offset * 2);
}

static void write_word(uint16_t offset, uint16_t value) {
	FLASH_WORD(FLASH_BASE + (uint32_t) offset * 2) = value;
}

void amd_reset(void) {
	write_word(0, AMD_CMD_RESET);
}

void amd_unlock(void) {
	write_word(AMD_UNLOCK_1_ADDRESS, AMD_CMD_UNLOCK_1);
	write_word(AMD_UNLOCK_2_ADDRESS, AMD_CMD_UNLOCK_2);
}

void amd_send_command(enum amd_command command) {
	amd_unlock();
	write_word(AMD_UNLOCK_1_ADDRESS, command);
}

void amd_enter_query(void) {
	write_word(AMD_QUERY_ADDRESS, AMD_CMD_CFI_QUERY);
}

bool amd_is_query_visible(void) {
	return read_word(CFI_QUERY_STRING) == 'Q' && read_word(CFI_QUERY_STRING + 1) == 'R' &&
		read_word(CFI_QUERY_STRING + 2) == 'Y';
}

static struct amd_limits read_limits(uint16_t typical_word, uint16_t max_word, uint32_t unit_us) {
	uint32_t typical_us = unit_us << read_word(typical_word);
	return (struct amd_limits) { typical_us, typical_us << read_word(max_word) };
}

static void read_geometry(struct amd_flash *flash) {
	flash->sector_size = (uint32_t) read_word(CFI_SECTOR_SIZE) << 8 | (uint32_t) read_word(CFI_SECTOR_SIZE + 1) << 16;
	flash->buffer_words = 1 << (read_word(CFI_BUFFER_SIZE) - 1);
	flash->word_program = read_limits(CFI_WORD_PROGRAM_TYPICAL, CFI_WORD_PROGRAM_MAX, 1);
	flash->buffer_program = read_limits(CFI_BUFFER_PROGRAM_TYPICAL, CFI_BUFFER_PROGRAM_MAX, 1);
	flash->sector_erase = read_limits(CFI_ERASE_TYPICAL, CFI_ERASE_MAX, 1000);
}

bool amd_open(struct amd_flash *flash) {
	EBU_BUSCON0 = BUS_CONTROL;
	amd_reset();
	amd_enter_query();
	bool is_found = amd_is_query_visible() && read_word(CFI_COMMAND_SET) == COMMAND_SET_AMD;
	if (is_found)
		read_geometry(flash);
	amd_reset();
	if (!is_found || flash->buffer_words > AMD_MAX_BUFFER_WORDS) {
		test_skip("AMD flash", "no suitable chip");
		return false;
	}

	amd_send_command(AMD_CMD_AUTOSELECT);
	flash->manufacturer = read_word(AMD_AUTOSELECT_MANUFACTURER);
	flash->device[0] = read_word(AMD_AUTOSELECT_DEVICE_1);
	flash->device[1] = read_word(AMD_AUTOSELECT_DEVICE_2);
	flash->device[2] = read_word(AMD_AUTOSELECT_DEVICE_3);
	amd_reset();
	printf("# ID %04X:%04X:%04X:%04X, sectors of %06lX, write buffer of %u words\n", flash->manufacturer,
		flash->device[0], flash->device[1], flash->device[2], flash->sector_size, flash->buffer_words);
	return true;
}

bool amd_open_blank_sector(struct amd_flash *flash, uint32_t *sector) {
	if (!amd_open(flash))
		return false;
	if (!amd_find_blank_sector(flash, FLASH_BASE + flash->sector_size, sector)) {
		test_skip("program and erase", "no blank sector");
		return false;
	}
	printf("# test sector %06lX\n", *sector);
	return true;
}

// The next sector is also in the visible part of the chip.
bool amd_find_blank_sector(const struct amd_flash *flash, uint32_t start, uint32_t *sector) {
	for (uint32_t address = start; address + flash->sector_size < FLASH_END; address += flash->sector_size) {
		test_watchdog_reset();
		if (amd_is_blank(address, flash->sector_size)) {
			*sector = address;
			return true;
		}
	}
	return false;
}

void amd_read_words(uint32_t address, uint16_t *data, uint16_t words) {
	for (uint16_t word = 0; word < words; word++)
		data[word] = FLASH_WORD(address + word * 2);
}

bool amd_has_words(uint32_t address, const uint16_t *data, uint16_t words) {
	for (uint16_t word = 0; word < words; word++) {
		if (FLASH_WORD(address + word * 2) != data[word])
			return false;
	}
	return true;
}

bool amd_is_blank(uint32_t address, uint32_t size) {
	const volatile uint16_t __huge *data = (const volatile uint16_t __huge *) address;
	uint16_t words = size / 2;
	for (uint16_t word = 0; word < words; word++) {
		if (*data++ != AMD_BLANK_WORD)
			return false;
		if ((word & BLANK_SERVE_MASK) == 0)
			wdt_serve();
	}
	return true;
}

void amd_fill_pattern(uint16_t *data, uint16_t words, uint16_t seed) {
	for (uint16_t word = 0; word < words; word++)
		data[word] = seed ^ (word * 0x0101);
}

stopwatch_t amd_start_word_program(uint32_t address, uint16_t value) {
	amd_send_command(AMD_CMD_PROGRAM);
	stopwatch_t start = stopwatch_get();
	FLASH_WORD(address) = value;
	return start;
}

stopwatch_t amd_start_buffer_program(uint32_t address, const uint16_t *data, uint16_t words) {
	amd_unlock();
	FLASH_WORD(address) = AMD_CMD_WRITE_TO_BUFFER;
	FLASH_WORD(address) = words - 1;
	for (uint16_t word = 0; word < words; word++)
		FLASH_WORD(address + word * 2) = data[word];
	stopwatch_t start = stopwatch_get();
	FLASH_WORD(address) = AMD_CMD_PROGRAM_BUFFER;
	return start;
}

stopwatch_t amd_start_erase(uint32_t sector) {
	amd_send_command(AMD_CMD_ERASE_SETUP);
	amd_unlock();
	stopwatch_t start = stopwatch_get();
	FLASH_WORD(sector) = AMD_CMD_ERASE_SECTOR;
	return start;
}

bool amd_wait_erase_started(uint32_t sector) {
	stopwatch_t start = stopwatch_get();
	while (!(FLASH_WORD(sector) & AMD_STATUS_ERASE_STARTED)) {
		if (stopwatch_elapsed_us(start) > ERASE_TIMER_TIMEOUT_US)
			return false;
	}
	return true;
}

// The stopwatch overflows during an erase, so the time is a sum of short intervals.
struct amd_operation amd_wait_ready(uint32_t address, stopwatch_t start, uint32_t timeout_us) {
	uint32_t timeout_ticks = timeout_us * (CPU_OSC_FREQ / 1000000) / STOPWATCH_DIVIDER;
	struct amd_operation operation = { .result = AMD_RESULT_TIMEOUT };
	uint32_t ticks = 0;
	stopwatch_t previous_time = start;
	uint16_t previous = FLASH_WORD(address);
	while (ticks <= timeout_ticks) {
		uint16_t status = FLASH_WORD(address);
		stopwatch_t now = stopwatch_get();
		ticks += (stopwatch_t) (now - previous_time);
		previous_time = now;
		if (((status ^ previous) & AMD_STATUS_TOGGLE) == 0) {
			operation.result = AMD_RESULT_DONE;
			break;
		}
		operation.toggles++;
		if (status & AMD_STATUS_TIME_EXCEEDED) {
			previous = FLASH_WORD(address);
			status = FLASH_WORD(address);
			bool is_toggling = ((status ^ previous) & AMD_STATUS_TOGGLE) != 0;
			operation.result = is_toggling ? AMD_RESULT_FAILED : AMD_RESULT_DONE;
			break;
		}
		previous = status;
		wdt_serve();
	}
	operation.elapsed_us = ticks * STOPWATCH_DIVIDER / (CPU_OSC_FREQ / 1000000);
	return operation;
}

struct amd_operation amd_wait_program(const struct amd_flash *flash, uint32_t address, stopwatch_t start) {
	return amd_wait_ready(address, start, 2 * flash->buffer_program.max_us);
}

// The next check of the test sets its usual time limit again.
struct amd_operation amd_wait_erase(const struct amd_flash *flash, uint32_t sector, stopwatch_t start) {
	wdt_set_max_execution_time(flash->sector_erase.max_us / 1000 + WATCHDOG_RESERVE_MS);
	return amd_wait_ready(sector, start, flash->sector_erase.max_us);
}

void amd_check_cleanup(const struct amd_flash *flash, uint32_t sector) {
	struct amd_operation erase = amd_wait_erase(flash, sector, amd_start_erase(sector));
	test_eq_u32("the cleanup erase completes", AMD_RESULT_DONE, erase.result);
	test_check("the cleanup erase blanks the sector", amd_is_blank(sector, flash->sector_size));
}
