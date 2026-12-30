// Counts turns of 257 clocks of the core and shows the value of the timer 2.
segment p 0100
mov 0x$0001 a0l
mov a0l [0x$TEAK_MCS_CFR]
mov 0x$0000 st0
mov 0x$0000 st1
mov 0x$0000 st2
mov 0x$FFFF a0l
mov a0l [0x$TEAK_TMR2_MAX]
mov 0x$TEAK_TMR2_CTRL_DT2ACT a0l
mov a0l [0x$TEAK_TMR2_CTRL]
mov 0x$0000 r4
mov 0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01FE) r3
mov r4 [r3]
mov [0x$TEAK_TMR2_CNT] a0
mov a0l [0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01FD)]
rep 0x00f3u8
nop
modr [r4++]
br 0x0000$0116 always
