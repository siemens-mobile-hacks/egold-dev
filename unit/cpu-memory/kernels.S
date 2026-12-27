#include "egold.h"
#include "kernels.h"

	.text

// uint16_t read_after_cp_COUNT(void): R1 that is used COUNT instructions after the write of CP.
	.macro read_after_cp count
	.globl _read_after_cp_\count
_read_after_cp_\count:
	push cp
	mov r1, #OLD_VALUE
	mov cp, #OTHER_BANK
	.rept \count
	nop
	.endr
	mov SCRATCH_WORD, r1
	nop
	pop cp
	nop
	nop
	mov r4, SCRATCH_WORD
	rets
	.endm

// uint16_t read_after_dpp_COUNT(void): the first word of the page in use COUNT instructions after the write of DPP2.
	.macro read_after_dpp count
	.globl _read_after_dpp_\count
_read_after_dpp_\count:
	push dpp2
	mov dpp2, #OLD_PAGE
	nop
	nop
	mov dpp2, #NEW_PAGE
	.rept \count
	nop
	.endr
	mov r4, 0x8000
	pop dpp2
	nop
	nop
	rets
	.endm

	read_after_cp 0
	read_after_cp 1
	read_after_cp 2
	read_after_dpp 0
	read_after_dpp 1

// uint16_t pop_after_sp(void): the value that POP takes right after the write of SP.
	.globl _pop_after_sp
_pop_after_sp:
	mov r5, sp
	mov r4, #NEW_VALUE
	push r4
	mov r4, #OLD_VALUE
	push r4
	nop
	nop
	mov r3, sp
	add r3, #2
	mov sp, r3
	pop r4
	nop
	nop
	mov sp, r5
	nop
	nop
	rets

// uint16_t switch_with_scxt(void): SCXT saves CP on the stack and loads the new bank; returns R1 of the new bank.
	.globl _switch_with_scxt
_switch_with_scxt:
	mov r1, #OLD_VALUE
	scxt cp, #OTHER_BANK
	nop
	nop
	mov SCRATCH_WORD, r1
	pop cp
	nop
	nop
	mov r4, #0
	cmp r1, #OLD_VALUE
	jmpr cc_nz, .Lbank_lost
	mov r4, SCRATCH_WORD
.Lbank_lost:
	rets

// uint16_t push_marks(uint16_t stack_size, uint16_t sp): pushes 3 marks with another STKSZ and returns the new SP.
// The physical stack of 128 words ends in R0 and R1 of the bank at FB00, so the kernel keeps a copy of both.
	.globl _push_marks
_push_marks:
	mov r15, r0
	mov r14, CORE_SYSCON
	mov r2, r14
	and r2, #0xffff - CORE_SYSCON_STKSZ
	or r2, r12
	mov r3, sp
	mov r5, CORE_STKOV
	mov r11, #0xf600
	mov CORE_STKOV, r11
	mov CORE_SYSCON, r2
	nop
	nop
	mov sp, r13
	nop
	nop
	mov r10, #STACK_MARK + 1
	push r10
	mov r10, #STACK_MARK + 2
	push r10
	mov r10, #STACK_MARK + 3
	push r10
	nop
	mov r4, sp
	mov CORE_SYSCON, r14
	nop
	nop
	mov sp, r3
	nop
	nop
	mov CORE_STKOV, r5
	mov PUSHED_R0, r0
	mov PUSHED_R1, r1
	mov r0, r15
	rets

// uint16_t read_over_64k(void): reads the word at FFFE + 1104.
	.globl _read_over_64k
_read_over_64k:
	mov r1, #0xfffe
	mov r4, [r1+#0x1104]
	rets

// uint16_t read_second_with_exts(void): the second word of a read with increment from 05'FFFE.
	.globl _read_second_with_exts
_read_second_with_exts:
	mov r1, #0xfffe
	exts #5, #2
	mov r4, [r1+]
	mov r4, [r1+]
	rets

// void set_lowest_bit(void): BSET of the bit 0 of the word at FD00, the bit address 0.
	.globl _set_lowest_bit
_set_lowest_bit:
	bset 0
	rets
