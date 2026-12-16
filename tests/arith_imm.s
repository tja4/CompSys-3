; Tests the 2-cell arithmetic/logic instructions with a constant (Fda0 - Fda7).
; Includes constants that need more than 12 bits (lui + addi) and negative values.
start:
        add  r3,r0,65520    ; r3 = -16
        add  r4,r0,3        ; r4 = 3
        add  r2,r0,20       ; small constant
        jmp  r1,r0,print
        add  r2,r0,2047     ; largest 12-bit positive constant
        jmp  r1,r0,print
        add  r2,r0,2048     ; first constant that needs lui
        jmp  r1,r0,print
        add  r2,r0,40000    ; large constant
        jmp  r1,r0,print
        add  r2,r3,100      ; -16 + 100 = 84
        jmp  r1,r0,print
        add  r2,r4,65535    ; 3 + 0xFFFF wraps to 2
        jmp  r1,r0,print
        sub  r2,r4,5        ; 3 - 5 = 0xFFFE
        jmp  r1,r0,print
        sub  r2,r3,40000    ; large constant subtracted
        jmp  r1,r0,print
        and  r2,r3,255
        jmp  r1,r0,print
        or   r2,r4,4096
        jmp  r1,r0,print
        xor  r2,r3,65535
        jmp  r1,r0,print
        sl   r2,r4,15       ; 3 << 15 = 0x8000
        jmp  r1,r0,print
        asr  r2,r3,2        ; -16 >> 2 = -4
        jmp  r1,r0,print
        asr  r2,r3,15       ; -16 >> 15 = -1 = 0xFFFF
        jmp  r1,r0,print
        lsr  r2,r3,4
        jmp  r1,r0,print
        add  r7,r0,10       ; exit
        sys
print:                      ; subroutine: print r2 and a newline, return via r1
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        jmp  r0,r1,0
