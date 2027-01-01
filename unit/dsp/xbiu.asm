// Repeats one transfer and reads the request bit one clock later in each turn.
segment p 0100
mov 0x$0001 a0l
mov a0l [0x$TEAK_MCS_CFR]
mov 0x$0000 st0
mov 0x$0000 st1
mov 0x$0000 st2
mov [0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01F0)] a0
mov a0l [0x$TEAK_XBIU_SD_ADDRL]
mov [0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01F1)] a0
mov a0l [0x$TEAK_XBIU_SD_ADDRH]
mov 0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x0000) r0
mov 0x$0000 r1
mov 0x$0080 a0
br 0x0000$0140 always

segment p 0140
mov [0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01F2)] a1
mov a1l [0x$TEAK_XBIU_CTRL]
rep r1
nop
mov [0x$TEAK_XBIU_CTRL] a1
mov a1l [r0++]
br 0x0000$0160 always

segment p 0160
mov [0x$TEAK_XBIU_CTRL] a1
and 0x$0001 a1
br 0x0000$0160 neq
modr [r1++]
dec a0 always
br 0x0000$0140 neq
mov 0x$A55A a0l
mov a0l [0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01F3)]
br 0x0000$0180 always

segment p 0180
br 0x0000$0180 always
