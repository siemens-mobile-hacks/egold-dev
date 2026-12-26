#include "egold.h"

	.text

// void scu_set_level(uint16_t password_command, uint16_t level_command)
	.globl _scu_set_level
_scu_set_level:
	mov r1, #0xaaaa
	mov r2, #0x5554
	extr #4
	mov SCU_SCUSLC, r1
	mov SCU_SCUSLC, r2
	mov SCU_SCUSLC, r12
	mov SCU_SCUSLC, r13
	rets

// void scu_write_unlocked(uint16_t unlock_command, uint16_t value): writes SYSCON1.
	.globl _scu_write_unlocked
_scu_write_unlocked:
	extr #2
	mov SCU_SCUSLC, r12
	mov SCU_SYSCON1, r13
	rets
