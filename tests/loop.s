; A loop that runs 1000 times, so the translated code is reused many times.
; Computes 1 + 2 + ... + 1000 = 500500, which is 41380 in 16 bits (500500 mod 65536).
start:
        add  r2,r0,0        ; sum
        add  r3,r0,1        ; i
        add  r4,r0,1001     ; limit
loop:   add  r2,r2,r3       ; sum += i
        add  r3,r3,1        ; i++
        jcc  ne,r3,r4,loop  ; repeat while i != 1001
        jmp  r1,r0,print
        add  r7,r0,10       ; exit
        sys
print:                      ; subroutine: print r2 and a newline, return via r1
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        jmp  r0,r1,0
