; Tests the 1-cell arithmetic/logic instructions (opcodes 0-7): add d,a,b etc.
; Uses a negative number (r3 = 65520 = -16) and a small one (r4 = 3).
start:
        add  r3,r0,65520    ; r3 = -16 (0xFFF0)
        add  r4,r0,3        ; r4 = 3
        add  r5,r0,65535    ; r5 = 0xFFFF
        add  r6,r0,1        ; r6 = 1
        add  r8,r0,12       ; r8 = 12 (big shift amount)
        add  r9,r0,32768    ; r9 = 0x8000 (most negative 16-bit number)
        add  r2,r3,r4       ; add
        jmp  r1,r0,print
        add  r2,r5,r6       ; add with 16-bit wraparound: 0xFFFF + 1 = 0
        jmp  r1,r0,print
        sub  r2,r4,r3       ; sub: 3 - (-16) = 19
        jmp  r1,r0,print
        sub  r2,r0,r6       ; sub below zero: 0 - 1 = 0xFFFF
        jmp  r1,r0,print
        and  r2,r3,r5       ; and
        jmp  r1,r0,print
        or   r2,r3,r4       ; or
        jmp  r1,r0,print
        xor  r2,r3,r5       ; xor
        jmp  r1,r0,print
        sl   r2,r4,r4       ; shift left: 3 << 3 = 24
        jmp  r1,r0,print
        sl   r2,r5,r8       ; shift left, bits fall off the top
        jmp  r1,r0,print
        asr  r2,r3,r4       ; arithmetic shift right of a negative number
        jmp  r1,r0,print
        asr  r2,r9,r8       ; asr 0x8000 by 12 -> 0xFFF8 (needs correct sign extension)
        jmp  r1,r0,print
        lsr  r2,r3,r4       ; logical shift right: no sign extension
        jmp  r1,r0,print
        lsr  r2,r9,r8       ; lsr 0x8000 by 12 -> 8
        jmp  r1,r0,print
        add  r7,r0,10       ; exit
        sys
print:                      ; subroutine: print r2 and a newline, return via r1
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        jmp  r0,r1,0
