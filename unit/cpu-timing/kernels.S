#include "egold.h"
#include "kernels.h"

	.text

// void kernel_*(void): runs the instruction KERNEL_REPEATS * KERNEL_LOOPS times.
// The code up to kernel_*_end works at any address that is a multiple of 4.
	.macro kernel name, repeats, instruction:vararg
	.balign 4
	.globl _kernel_\name, _kernel_\name\()_end
_kernel_\name:
	mov [-r0], r6
	mov [-r0], r7
	mov [-r0], r8
	mov r8, #KERNEL_EXTERNAL_WORD
	mov r7, #KERNEL_INTERNAL_WORD
	mov r6, #1
	mov r4, #KERNEL_LOOPS
	nop
	nop
	nop
.Lloop_\name:
	.rept \repeats
	\instruction
	.endr
	sub r4, #1
	jmpr cc_nz, .Lloop_\name
	mov r8, [r0+]
	mov r7, [r0+]
	mov r6, [r0+]
	rets
	ret
_kernel_\name\()_end:
	.endm

	.macro jump instruction:vararg
	\instruction, .Lnext_\@
.Lnext_\@:
	.endm

	kernel empty, 0, nop
	kernel nop, KERNEL_REPEATS, nop
	kernel add_registers, KERNEL_REPEATS, add r5, r6
	kernel load_constant, KERNEL_REPEATS, mov r5, #0x1234
	kernel load_indexed, KERNEL_REPEATS, mov r5, [r7+#2]
	kernel read_internal, KERNEL_REPEATS, mov r5, [r7]
	kernel read_sfr, KERNEL_REPEATS, mov r5, GPT_CAPREL
	kernel read_external, KERNEL_REPEATS, mov r5, [r8]
	kernel write_external, KERNEL_REPEATS, mov [r8], r5
	kernel multiply, KERNEL_REPEATS, mulu r5, r6
	kernel divide, KERNEL_REPEATS, divu r6
	kernel jump_taken, KERNEL_REPEATS, jump jmpr cc_uc
	kernel jump_not_taken, KERNEL_REPEATS, jump jmpr cc_z
	kernel bit_jump_taken, KERNEL_REPEATS, jump jb r6.0
	kernel bit_jump_not_taken, KERNEL_REPEATS, jump jb r6.1
	kernel call_return, KERNEL_REPEATS, callr _kernel_call_return_end - 2
