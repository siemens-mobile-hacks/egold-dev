	.section .text.start,"ax",@progbits
	.globl _start
_start:
	mov psw, #0
	mov dpp0, #0
	mov dpp1, #1
	mov dpp2, #2
	mov dpp3, #3
	mov cp, #0xfb00
	mov stkov, #0xfc00
	mov stkun, #0xfdfe
	mov sp, #0xfdfe
	mov r1, #__bss_start
	mov r2, #__bss_end
	mov r3, #0
.Lclear:
	cmp r1, r2
	jmpr cc_z, .Lmain
	mov [r1], r3
	add r1, #2
	jmpr cc_uc, .Lclear
.Lmain:
	mov dpp1, #2
	mov dpp2, #1
	mov r0, #__stack_top
	calls seg(_main), sof(_main)
.Lhalt:
	jmpr cc_uc, .Lhalt
