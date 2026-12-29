#include "amd.h"
#include "printf.h"

#define PROGRAM_VALUE 0x5A3C
#define PROGRAM_DELAYS 16
#define PROGRAM_DELAY_STEP_US 5
#define PROGRAM_SUSPEND_MAX_US 15
#define ERASE_SUSPEND_MAX_US 20
#define ERASE_TIMER_US 50
#define SUSPEND_TIMEOUT_TICKS (CPU_OSC_FREQ / 1000 / STOPWATCH_DIVIDER)
#define MEASUREMENT_ERROR_US 5

struct suspend_trace {
	uint16_t before;
	uint32_t latency_us;
	uint16_t suspended[2];
	uint16_t resumed;
	stopwatch_t resume_time;
};

static const uint32_t ERASE_DELAYS_US[] = { 0, 20, 100, 1000, 20000 };

static struct amd_flash flash;
static uint32_t sector;

static void wait_since(stopwatch_t start, uint32_t us) {
	while (stopwatch_elapsed_us(start) < us)
		;
}

static uint16_t read_change(uint32_t address) {
	uint16_t first = FLASH_WORD(address);
	return first ^ FLASH_WORD(address);
}

// A short loop: the general wait adds about 20 us.
static uint32_t suspend_and_measure(uint32_t address) {
	stopwatch_t issued = stopwatch_get();
	FLASH_WORD(FLASH_BASE) = AMD_CMD_SUSPEND;
	stopwatch_t now;
	uint16_t change;
	do {
		now = stopwatch_get();
		change = read_change(address);
	} while ((change & AMD_STATUS_TOGGLE) && (stopwatch_t) (now - issued) < SUSPEND_TIMEOUT_TICKS);
	return (uint32_t) (stopwatch_t) (now - issued) * STOPWATCH_DIVIDER / (CPU_OSC_FREQ / 1000000);
}

static struct suspend_trace suspend_after(uint32_t address, stopwatch_t start, uint32_t delay_us) {
	struct suspend_trace trace;
	wait_since(start, delay_us);
	trace.before = read_change(address);
	trace.latency_us = suspend_and_measure(address);
	trace.suspended[0] = FLASH_WORD(address);
	trace.suspended[1] = FLASH_WORD(address);
	trace.resume_time = stopwatch_get();
	FLASH_WORD(FLASH_BASE) = AMD_CMD_RESUME;
	trace.resumed = read_change(address);
	return trace;
}

static void test_program_suspend(void) {
	uint16_t suspends = 0;
	uint32_t worst_us = 0;
	bool is_every_word_written = true;

	test_category("Program suspend at every stage");
	for (uint16_t i = 0; i < PROGRAM_DELAYS; i++) {
		uint32_t address = sector + i * 2;
		stopwatch_t start = amd_start_word_program(address, PROGRAM_VALUE);
		struct suspend_trace trace = suspend_after(address, start, i * PROGRAM_DELAY_STEP_US);
		struct amd_operation rest = amd_wait_program(&flash, address, trace.resume_time);
		is_every_word_written &= FLASH_WORD(address) == PROGRAM_VALUE;
		if (!(trace.before & AMD_STATUS_TOGGLE))
			break;
		bool is_resumed = (trace.resumed & AMD_STATUS_TOGGLE) != 0;
		printf("# after %2u us: latency %lu us, resumed %u, rest %lu us\n", i * PROGRAM_DELAY_STEP_US,
			trace.latency_us, is_resumed, rest.elapsed_us);
		if (is_resumed) {
			suspends++;
			worst_us = trace.latency_us > worst_us ? trace.latency_us : worst_us;
		}
	}
	test_check("every program completes", is_every_word_written);
	test_check("a program suspends", suspends > 0);
	test_check("a program suspends within the documented time",
		worst_us <= PROGRAM_SUSPEND_MAX_US + MEASUREMENT_ERROR_US);
}

static void test_erase_timer(void) {
	test_category("Erase timer");
	stopwatch_t start = amd_start_erase(sector);
	uint16_t status = FLASH_WORD(sector);
	bool is_started = amd_wait_erase_started(sector);
	uint32_t timer_us = stopwatch_elapsed_us(start);
	struct amd_operation erase = amd_wait_erase(&flash, sector, start);
	printf("# DQ3 rises after %lu us\n", timer_us);
	test_eq_u32("DQ3 is low right after the command", 0, status & AMD_STATUS_ERASE_STARTED);
	test_check("DQ3 rises", is_started);
	test_check("the timer runs at least for the documented 50 us", timer_us >= ERASE_TIMER_US);
	test_eq_u32("the erase completes", AMD_RESULT_DONE, erase.result);
}

static void test_erase_cancel(void) {
	test_category("Reset before the erase starts");
	amd_wait_program(&flash, sector, amd_start_word_program(sector, PROGRAM_VALUE));
	amd_start_erase(sector);
	amd_reset();
	test_eq_u32("a reset cancels the erase", PROGRAM_VALUE, FLASH_WORD(sector));
}

static void test_erase_suspend(void) {
	test_category("Erase suspend at every stage");
	for (uint16_t i = 0; i < ARRAY_SIZE(ERASE_DELAYS_US); i++) {
		struct suspend_trace trace = suspend_after(sector, amd_start_erase(sector), ERASE_DELAYS_US[i]);
		struct amd_operation erase = amd_wait_erase(&flash, sector, trace.resume_time);
		uint16_t change = trace.suspended[0] ^ trace.suspended[1];
		printf("# after %lu us: latency %lu us, status %04X %04X, rest %lu us\n", ERASE_DELAYS_US[i],
			trace.latency_us, trace.suspended[0], trace.suspended[1], erase.elapsed_us);
		test_eq_u32("only DQ2 toggles in the suspended sector", AMD_STATUS_ERASE_TOGGLE,
			change & (AMD_STATUS_TOGGLE | AMD_STATUS_ERASE_TOGGLE));
		test_check("the erase continues after the resume", (trace.resumed & AMD_STATUS_TOGGLE) != 0);
		test_check("an erase suspends within the documented time",
			trace.latency_us <= ERASE_SUSPEND_MAX_US + MEASUREMENT_ERROR_US);
		test_eq_u32("the erase completes", AMD_RESULT_DONE, erase.result);
	}
	test_check("the sector is blank", amd_is_blank(sector, flash.sector_size));
}

static void test_two_sectors(void) {
	uint32_t second = sector + flash.sector_size;

	test_category("Two sectors in one erase");
	if (!amd_is_blank(second, flash.sector_size)) {
		test_skip("two sectors", "the next sector is not blank");
		return;
	}
	amd_wait_program(&flash, sector, amd_start_word_program(sector, 0));
	amd_wait_program(&flash, second, amd_start_word_program(second, 0));
	amd_start_erase(sector);
	stopwatch_t start = stopwatch_get();
	FLASH_WORD(second) = AMD_CMD_ERASE_SECTOR;
	struct amd_operation erase = amd_wait_erase(&flash, sector, start);
	printf("# both sectors: %lu us\n", erase.elapsed_us);
	test_eq_u32("the erase completes", AMD_RESULT_DONE, erase.result);
	test_check("the first sector is blank", amd_is_blank(sector, flash.sector_size));
	if (!test_check("the second sector is blank", amd_is_blank(second, flash.sector_size)))
		amd_check_cleanup(&flash, second);
}

int main(void) {
	test_start("AMD flash suspend");
	if (!amd_open_blank_sector(&flash, &sector))
		return test_finish();
	test_program_suspend();
	test_erase_timer();
	test_erase_cancel();
	test_erase_suspend();
	test_two_sectors();
	return test_finish();
}
