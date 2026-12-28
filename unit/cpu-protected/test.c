#include "irq.h"
#include "kernels.h"
#include "printf.h"
#include "test.h"

#define RESULT(address) (*(volatile uint16_t __huge *) (uint32_t) (address))
#define PROTECTED_BYTES 3
// The counter adds 1 every 20 us.
#define COUNTER_US 200

// The bytes after the opcode are its complement and two copies of it.
#define FIRST_WORD(opcode) ((uint16_t) ((opcode) | ((uint16_t) ~(opcode) << 8)))
#define SECOND_WORD(opcode) ((uint16_t) ((opcode) * 0x0101U))

enum protected_opcode {
	OPCODE_IDLE = 0x87,
	OPCODE_DISWDT = 0xA5,
	OPCODE_SRVWDT = 0xA7,
	OPCODE_EINIT = 0xB5,
	OPCODE_SRST = 0xB7,
};

struct protected_case {
	const char *name;
	enum protected_opcode opcode;
};

void run_instruction(uint16_t first_word, uint16_t second_word);
void instruction_ip(void);
void handle_class_b(void);

static const struct protected_case PROTECTED_CASES[] = {
	{ "IDLE", OPCODE_IDLE },
	{ "DISWDT", OPCODE_DISWDT },
	{ "SRVWDT", OPCODE_SRVWDT },
	{ "EINIT", OPCODE_EINIT },
	{ "SRST", OPCODE_SRST },
};

static void watchdog_service(void) {
	__asm__ volatile("srvwdt");
}

static bool run_and_detect_fault(uint16_t first_word, uint16_t second_word) {
	RESULT(RESULT_FLAGS) = 0;
	RESULT(RESULT_IP) = 0;
	run_instruction(first_word, second_word);
	return RESULT(RESULT_FLAGS) == CORE_TFR_PRTFLT && RESULT(RESULT_IP) == (uint16_t) (uint32_t) instruction_ip;
}

// Runs the instruction with every wrong bit in the bytes after the opcode.
static void test_wrong_bits(const struct protected_case *instruction) {
	test_category(instruction->name);
	for (uint16_t byte = 0; byte < PROTECTED_BYTES; byte++) {
		uint16_t faults = 0;
		for (uint16_t bit = 0; bit < 8; bit++) {
			uint32_t error = 1UL << (8 * (byte + 1) + bit);
			watchdog_service();
			faults += run_and_detect_fault(FIRST_WORD(instruction->opcode) ^ (uint16_t) error,
				SECOND_WORD(instruction->opcode) ^ (uint16_t) (error >> 16));
		}
		printf("# byte %u\n", byte + 2);
		test_eq_u32("every wrong bit calls the class B trap", 8, faults);
	}
}

static bool is_initialization_open(void) {
	return (WDT_WDTCON & WDT_WDTCON_PONR) != 0;
}

static bool can_change_syscon(void) {
	uint16_t saved = CORE_SYSCON;
	CORE_SYSCON = saved ^ CORE_SYSCON_VISIBLE;
	bool is_changed = CORE_SYSCON == (saved ^ CORE_SYSCON_VISIBLE);
	CORE_SYSCON = saved;
	return is_changed;
}

// The manual gives an instruction with wrong bytes no effect, but the PMB7850 still ends the initialization.
static void test_effect_of_einit(bool is_open_before, bool is_syscon_open_before) {
	watchdog_service();
	test_check("the initialization is open before EINIT", is_open_before);
	watchdog_service();
	test_check("a wrong EINIT ends the initialization", !is_initialization_open());
	test_check("SYSCON is writable before EINIT", is_syscon_open_before);
	test_check("a wrong EINIT locks SYSCON", !can_change_syscon());
}

static bool run_and_detect_restart(uint16_t first_word, uint16_t second_word) {
	watchdog_service();
	test_delay_us(COUNTER_US);
	uint16_t before = WDT_WDT;
	run_instruction(first_word, second_word);
	return WDT_WDT < before;
}

static void test_effect_of_srvwdt(void) {
	uint16_t restarts = 0;
	for (uint16_t bit = 8; bit < 32; bit++) {
		uint32_t error = 1UL << bit;
		restarts += run_and_detect_restart(FIRST_WORD(OPCODE_SRVWDT) ^ (uint16_t) error,
			SECOND_WORD(OPCODE_SRVWDT) ^ (uint16_t) (error >> 16));
	}
	bool is_restarted = run_and_detect_restart(FIRST_WORD(OPCODE_SRVWDT), SECOND_WORD(OPCODE_SRVWDT));
	test_eq_u32("a wrong SRVWDT does not restart the counter", 0, restarts);
	watchdog_service();
	test_check("the right SRVWDT restarts the counter", is_restarted);
	watchdog_service();
}

// The loader has already executed SRVWDT, so DISWDT has no effect that a test can see. A wrong IDLE or SRST would stop
// the test.
int main(void) {
	WDT_WDTCON = WDT_WDTCON_WDTIN | WDT_WDTCON_WDTPRE;
	watchdog_service();
	test_start("Protected instructions");
	irq_set_handler(TRAP_CLASS_B, handle_class_b);
	for (unsigned int index = 0; index < ARRAY_SIZE(PROTECTED_CASES); index++) {
		bool is_open_before = is_initialization_open();
		bool is_syscon_open_before = can_change_syscon();
		test_wrong_bits(&PROTECTED_CASES[index]);
		if (PROTECTED_CASES[index].opcode == OPCODE_EINIT)
			test_effect_of_einit(is_open_before, is_syscon_open_before);
		if (PROTECTED_CASES[index].opcode == OPCODE_SRVWDT)
			test_effect_of_srvwdt();
	}
	test_install_trap_handlers();
	int status = test_finish();
	watchdog_service();
	return status;
}
