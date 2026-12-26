#include "irq.h"
#include "printf.h"
#include "test.h"

#define SOFTWARE_TRAP 0x7F

#define SEGMENT_SIZE 0x10000UL
#define PAGE_SIZE 0x4000
#define DPP2_RANGE 0x8000
// The internal RAM above the bank of start.S.
#define TEST_BANK 0xFB40

struct trap_case {
	const char *name;
	void (*run)(void);
	void (*expected_ip)(void);
	uint16_t trap;
	uint16_t flags;
	uint16_t level;
	uint16_t address_offset;
};

volatile uint16_t trap_flags;
volatile uint16_t trap_psw;
volatile uint16_t trap_ip;
volatile uint16_t trap_csp;
volatile uint32_t trap_resume;

void trap_capture(void);
void trap_software(void);
void trap_software_ip(void);
void trap_undefined_opcode(void);
void trap_undefined_opcode_ip(void);
void trap_protection_fault(void);
void trap_protection_fault_ip(void);
void trap_illegal_operand(void);
void trap_illegal_operand_ip(void);
void trap_illegal_instruction(void);
void trap_illegal_instruction_ip(void);
void trap_stack_overflow(void);
void trap_stack_overflow_ip(void);
void trap_stack_underflow(void);
void trap_stack_underflow_ip(void);
uint16_t cpu_bank_switch(uint16_t bank);
uint16_t cpu_read_through_dpp2(uint16_t page, uint16_t address);

static const struct trap_case TRAP_CASES[] = {
	{ "software trap", trap_software, trap_software_ip, SOFTWARE_TRAP, 0, 0, 0 },
	{ "undefined opcode", trap_undefined_opcode, trap_undefined_opcode_ip, TRAP_CLASS_B, CORE_TFR_UNDOPC, 15, 0 },
	{ "protection fault", trap_protection_fault, trap_protection_fault_ip, TRAP_CLASS_B, CORE_TFR_PRTFLT, 15, 0 },
	{ "illegal word operand", trap_illegal_operand, trap_illegal_operand_ip, TRAP_CLASS_B, CORE_TFR_ILLOPA, 15, 0 },
	{ "illegal instruction", trap_illegal_instruction, trap_illegal_instruction_ip, TRAP_CLASS_B, CORE_TFR_ILLINA, 15, 1 },
	{ "stack overflow", trap_stack_overflow, trap_stack_overflow_ip, TRAP_STACK_OVERFLOW, CORE_TFR_STKOF, 15, 0 },
	{ "stack underflow", trap_stack_underflow, trap_stack_underflow_ip, TRAP_STACK_UNDERFLOW, CORE_TFR_STKUF, 15, 0 },
};

static void test_vectors(void) {
	test_category("Vector table");
	volatile uint16_t __huge *vectors = (volatile uint16_t __huge *) 0;
	bool is_writable = true;
	for (uint16_t index = 0; index < 0x100; index++) {
		uint16_t saved = vectors[index];
		vectors[index] = 0x5AA5 ^ index;
		is_writable &= vectors[index] == (0x5AA5 ^ index);
		vectors[index] = saved;
	}
	test_check("the vectors at the address 0 are in RAM", is_writable);
}

static void test_traps(void) {
	test_category("Traps");
	for (unsigned int index = 0; index < ARRAY_SIZE(TRAP_CASES); index++) {
		const struct trap_case *trap = &TRAP_CASES[index];
		irq_set_handler(trap->trap, trap_capture);
		trap_flags = 0xFFFF;
		trap->run();
		uint32_t expected_address = (uint32_t) trap->expected_ip + trap->address_offset;
		test_eq_u32(trap->name, trap->flags, trap_flags);
		test_eq_u32("priority level in the handler", trap->level, trap_psw >> CORE_PSW_ILVL_SHIFT);
		test_eq_u32("saved address", expected_address, trap_csp * SEGMENT_SIZE + trap_ip);
	}
	test_install_trap_handlers();
}

static void test_register_banks(void) {
	test_category("Register banks");
	volatile uint16_t __huge *bank = (volatile uint16_t __huge *) TEST_BANK;
	bank[1] = 0;
	test_eq_u32("R1 of the previous bank is preserved", 0x1234, cpu_bank_switch(TEST_BANK));
	test_eq_u32("R1 of the new bank is in the internal RAM", 0x5678, bank[1]);
}

static void test_data_pages(void) {
	test_category("Data page pointers");
	static volatile uint16_t __huge value = 0xCAFE;
	uint32_t location = (uint32_t) &value;
	uint16_t page = location / PAGE_SIZE;
	uint16_t address = DPP2_RANGE + location % PAGE_SIZE;
	test_eq_u32("DPP2 selects a 16 KiB page", 0xCAFE, cpu_read_through_dpp2(page, address));
	value = 0xBEEF;
	test_eq_u32("a changed word is visible through DPP2", 0xBEEF, cpu_read_through_dpp2(page, address));
}

int main(void) {
	test_start("C166S core");
	test_vectors();
	test_traps();
	test_register_banks();
	test_data_pages();
	return test_finish();
}
