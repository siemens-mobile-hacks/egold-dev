#include "gpio.h"
#include "irq.h"
#include "wdt.h"

	.equ APP_SEGMENT, 2
	.equ RAM_SEGMENTS, 32
	.equ RGSZ_2M, 9

	.equ SYSCON_VALUE, CORE_SYSCON_VISIBLE | CORE_SYSCON_XPEN | CORE_SYSCON_CSCFG | CORE_SYSCON_ROMEN | \
		CORE_SYSCON_ROMS1 | CORE_SYSCON_STKSZ_WORDS512
	.equ RAM_WAIT_STATES, 2
	.equ BUSCON_VALUE, ((15 - RAM_WAIT_STATES) << EBU_BUSCON1__MCTC_SHIFT) | EBU_BUSCON1__RWDC | EBU_BUSCON1__MTTC | \
		EBU_BUSCON1__BTYP_DEMUX_16BIT | EBU_BUSCON1__BUSACT
	.equ FLASHIN_VALUE, PCL_FLASHIN_WRITE_ENABLE_CS0_ENABLED | PCL_FLASHIN_WRITE_ENABLE_CS1_ENABLED

	.text
	.globl _start
_start:
#ifndef KEEP_WATCHDOG
	diswdt
#endif
	mov psw, #0
	mov dpp3, #3
	mov cp, #0xfb00
	mov dpp0, #0
	mov r2, #RGSZ_2M
	mov r1, #0x9802
	mov PORT_P8ALT0, r1
	mov r1, #0x0802
	mov PORT_P8ALT1, r1
	mov r1, #SYSCON_VALUE
	mov CORE_SYSCON, r1
	mov r1, #FLASHIN_VALUE
	mov PCL_FLASHIN, r1
	bset GPIO_PM_WADOG
	bset GPIO_DIR_BIT(GPIO_PM_WADOG)

	mov r1, #BUSCON_VALUE
	mov r7, #0
	mov EBU_BUSCON1_1, r7
	mov EBU_ADDRSEL1_1, r7
	mov EBU_BUSCON1_0, r1
	mov EBU_ADDRSEL1_0, r2
	mov r0, #0x0200
	mov r4, #0x5aa5
	callr .Lprobe
	jmpr cc_z, .Lready
	mov EBU_BUSCON1_0, r7
	mov EBU_ADDRSEL1_0, r7
	mov EBU_BUSCON1_1, r1
	mov EBU_ADDRSEL1_1, r2
	callr .Lprobe
	jmpr cc_nz, .Lerror

.Lready:
	mov GPT_T3, r7
	mov r1, #WDT_TIMER_CONTROL
	mov GPT_T3CON, r1
	mov r6, #WDT_TIMER_TICKS_PER_SECOND
	mov r3, #0xa7
	callr .Lsend
	callr .Lrecv
	movb rl2, rl3
	callr .Lrecv
	movb rh2, rl3
	callr .Lrecv
	mov r4, r3
	sub r2, #1
	subc r4, #0
	cmp r4, #(RAM_SEGMENTS - APP_SEGMENT - 1)
	jmpr cc_ugt, .Lerror
	mov r0, #0
	mov r1, #APP_SEGMENT
	movb rl5, #0
.Lcopy:
	callr .Lrecv
	exts r1, #2
	movb [r0], rl3
	xorb rl5, [r0]
	add r0, #1
	addc r1, #0
	sub r2, #1
	subc r4, #0
	jmpr cc_nc, .Lcopy
	callr .Lrecv
	cmpb rl3, rl5
	jmpr cc_nz, .Lerror
	mov r3, #0xa5
	callr .Lsend
	jmps APP_SEGMENT, 0

.Lerror:
	mov r3, #0x5a
	callr .Lsend
	srst
.Lsend:
	bclr IRQ_REQUEST_BIT(ASC0_TX_IRQ)
	mov ASC0_TBUF, r3
.Lwait:
	jnb IRQ_REQUEST_BIT(ASC0_TX_IRQ), .Lwait
	ret
.Lrecv:
#ifdef KEEP_WATCHDOG
	srvwdt
#endif
	jnb IRQ_REQUEST_BIT(ASC0_RX_IRQ), .Lrecv
	cmp r6, GPT_T3
	jmpr cc_ugt, .Lread
	bmovn GPIO_PM_WADOG, GPIO_PM_WADOG
	mov GPT_T3, r7
.Lread:
	bclr IRQ_REQUEST_BIT(ASC0_RX_IRQ)
	movbz r3, ASC0_RBUF
	ret
.Lprobe:
	mov [r0], r4
	mov 0x0210, r7
	cmp r4, [r0]
	ret
