#include "irq.h"
#include "printf.h"
#include "stubs.h"
#include "test.h"

#define RESULT(address) (*(volatile uint16_t __huge *) (uint32_t) (address))
#define CORE_LEVEL 3

void vector_stubs(void);
void trap_calls(void);

static void call_trap(uint16_t number) {
	RESULT(RESULT_TRAP) = 0;
	((void (*)(void)) ((uint32_t) trap_calls + (number - FIRST_TRAP) * TRAP_CALL_SIZE))();
}

// The trap 0 is the reset vector, so it has no test.
int main(void) {
	test_start("Vectors of TRAP");
	for (uint16_t index = 0; index < TRAP_COUNT; index++)
		irq_set_handler(FIRST_TRAP + index, (irq_handler_t) ((uint32_t) vector_stubs + index * STUB_SIZE));

	CORE_PSW |= CORE_LEVEL << CORE_PSW_ILVL_SHIFT;
	uint16_t wrong_levels = 0;
	uint16_t wrong_flags = 0;
	uint16_t wrong_vectors = 0;
	for (uint16_t number = FIRST_TRAP; number < FIRST_TRAP + TRAP_COUNT; number++) {
		call_trap(number);
		if (RESULT(RESULT_TRAP) != number + TRAP_MARK) {
			printf("# TRAP %u: %04X\n", number, RESULT(RESULT_TRAP));
			wrong_vectors++;
		}
		wrong_levels += (RESULT(RESULT_PSW) & CORE_PSW_ILVL) != CORE_LEVEL << CORE_PSW_ILVL_SHIFT;
		wrong_flags += RESULT(RESULT_FLAGS) != 0;
	}
	CORE_PSW &= ~CORE_PSW_ILVL;
	test_install_trap_handlers();
	test_eq_u32("every number from 1 to 127 calls its vector", 0, wrong_vectors);
	test_eq_u32("TRAP keeps the core level", 0, wrong_levels);
	test_eq_u32("TRAP sets no flag in TFR", 0, wrong_flags);
	return test_finish();
}
