#include "gpio.h"
#include "wdt.h"

	.section .text.start,"ax",@progbits
	.globl _start
_start:
	mov psw, #0
	mov dpp0, #0
	mov dpp3, #3
	mov cp, #0xfb00
	mov stkov, #0xfc00
	mov stkun, #0xfdfe
	mov sp, #0xfdfe
	mov r1, #sof(__bss_start)
	mov r2, #seg(__bss_start)
	mov r3, #sof(__bss_end)
	mov r4, #seg(__bss_end)
	mov r5, #0
	mov r6, #WDT_TIMER_TICKS_PER_SECOND
.Lclear:
	cmp r2, r4
	jmpr cc_nz, .Lstore
	cmp r1, r3
	jmpr cc_z, .Lmain
.Lstore:
	exts r2, #1
	mov [r1], r5
	add r1, #2
	jmpr cc_nc, .Lclear
	add r2, #1
	cmp r6, GPT_T3
	jmpr cc_ugt, .Lclear
	bmovn GPIO_PM_WADOG, GPIO_PM_WADOG
	mov GPT_T3, r5
	jmpr cc_uc, .Lclear
.Lmain:
	mov dpp1, #2
	mov dpp2, #1
	mov r0, #__stack_top
	calls seg(_main), sof(_main)
.Lhalt:
	jmpr cc_uc, .Lhalt
