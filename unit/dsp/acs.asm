// Runs the steps of the add-compare-select unit: takes ext0-ext3 from r0 and puts ext0-ext3 to r1.
// The loads go through a0, because a direct move from the X RAM to ext0-ext3 writes FFFF.
segment p 0100
mov 0x$0001 a0l
mov a0l [0x$TEAK_MCS_CFR]
mov 0x$0000 st0
mov 0x$0000 st1
mov 0x$0000 st2
mov 0x$1000 r0
mov 0x$1100 r1
bkrep 0x000bu8 0x0000$0121
mov [r0++] a0
mov a0l ext0
mov [r0++] a0
mov a0l ext1
mov [r0++] a0
mov a0l ext2
mov [r0++] a0
mov a0l ext3
nop
nop
mov ext0 a0
mov a0l [r1++]
mov ext1 a0
mov a0l [r1++]
mov ext2 a0
mov a0l [r1++]
mov ext3 a0
mov a0l [r1++]
// The reset of the DSP loses the last word that was written to a RAM.
mov a0l [r1]
mov 0x$A55A a0l
mov a0l [0x$TEAK_ADDR(TEAK_SHARED_RAM_BASE, 0x01FF)]
br 0x0000$0127 always
