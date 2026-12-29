#pragma once

#include "test.h"

#define FLASH_WORD(address) (*(volatile uint16_t __huge *) (address))
#define FLASH_BYTE(address) (*(volatile uint8_t __huge *) (address))

// The lowest megabytes belong to the RAM of the chip select 1. The upper half of the chip needs A23, which is off.
#define FLASH_BASE 0x200000UL
#define FLASH_END 0x800000UL

#define AMD_UNLOCK_1_ADDRESS 0x555
#define AMD_UNLOCK_2_ADDRESS 0x2AA
#define AMD_QUERY_ADDRESS 0x55
#define AMD_SAMPLE_WORDS 4
#define AMD_DEVICE_WORDS 3
#define AMD_MAX_BUFFER_WORDS 16
#define AMD_BLANK_WORD 0xFFFF
#define AMD_STATUS_BUFFER_ABORT BIT(1)
#define AMD_STATUS_ERASE_TOGGLE BIT(2)
#define AMD_STATUS_ERASE_STARTED BIT(3)
#define AMD_STATUS_TIME_EXCEEDED BIT(5)
#define AMD_STATUS_TOGGLE BIT(6)
#define AMD_STATUS_DATA_POLLING BIT(7)

enum amd_command {
	AMD_CMD_EXIT_CONFIRM = 0x00,
	AMD_CMD_UNLOCK_BYPASS = 0x20,
	AMD_CMD_WRITE_TO_BUFFER = 0x25,
	AMD_CMD_PROGRAM_BUFFER = 0x29,
	AMD_CMD_ERASE_SECTOR = 0x30,
	AMD_CMD_RESUME = 0x30,
	AMD_CMD_UNLOCK_2 = 0x55,
	AMD_CMD_ERASE_SETUP = 0x80,
	AMD_CMD_ENTER_SECSI = 0x88,
	AMD_CMD_AUTOSELECT = 0x90,
	AMD_CMD_EXIT = 0x90,
	AMD_CMD_CFI_QUERY = 0x98,
	AMD_CMD_PROGRAM = 0xA0,
	AMD_CMD_UNLOCK_1 = 0xAA,
	AMD_CMD_SUSPEND = 0xB0,
	AMD_CMD_RESET = 0xF0,
};

enum amd_autoselect_word {
	AMD_AUTOSELECT_MANUFACTURER = 0x00,
	AMD_AUTOSELECT_DEVICE_1 = 0x01,
	AMD_AUTOSELECT_PROTECTION = 0x02,
	AMD_AUTOSELECT_INDICATOR = 0x03,
	AMD_AUTOSELECT_DEVICE_2 = 0x0E,
	AMD_AUTOSELECT_DEVICE_3 = 0x0F,
};

enum amd_result {
	AMD_RESULT_DONE,
	AMD_RESULT_FAILED,
	AMD_RESULT_TIMEOUT,
};

struct amd_limits {
	uint32_t typical_us;
	uint32_t max_us;
};

struct amd_flash {
	uint16_t manufacturer;
	uint16_t device[AMD_DEVICE_WORDS];
	uint32_t sector_size;
	uint16_t buffer_words;
	struct amd_limits word_program;
	struct amd_limits buffer_program;
	struct amd_limits sector_erase;
};

struct amd_operation {
	enum amd_result result;
	uint32_t toggles;
	uint32_t elapsed_us;
};

// Both skip the test and return false when they do not find what they look for.
bool amd_open(struct amd_flash *flash);
bool amd_open_blank_sector(struct amd_flash *flash, uint32_t *sector);
bool amd_find_blank_sector(const struct amd_flash *flash, uint32_t start, uint32_t *sector);

void amd_reset(void);
void amd_unlock(void);
void amd_send_command(enum amd_command command);
void amd_enter_query(void);
bool amd_is_query_visible(void);
void amd_read_words(uint32_t address, uint16_t *data, uint16_t words);
bool amd_has_words(uint32_t address, const uint16_t *data, uint16_t words);
bool amd_is_blank(uint32_t address, uint32_t size);
void amd_fill_pattern(uint16_t *data, uint16_t words, uint16_t seed);

// The start functions return the time of their last write.
stopwatch_t amd_start_word_program(uint32_t address, uint16_t value);
stopwatch_t amd_start_buffer_program(uint32_t address, const uint16_t *data, uint16_t words);
stopwatch_t amd_start_erase(uint32_t sector);
bool amd_wait_erase_started(uint32_t sector);
struct amd_operation amd_wait_ready(uint32_t address, stopwatch_t start, uint32_t timeout_us);
struct amd_operation amd_wait_program(const struct amd_flash *flash, uint32_t address, stopwatch_t start);
struct amd_operation amd_wait_erase(const struct amd_flash *flash, uint32_t sector, stopwatch_t start);
void amd_check_cleanup(const struct amd_flash *flash, uint32_t sector);
