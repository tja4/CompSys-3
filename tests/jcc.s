; Tests all 6 jcc conditions, each once where it jumps and once where it does not.
; Prints 1 if the jump was taken, 0 otherwise. r3 = -16 (signed) / 65520 (unsigned).
start:
        add  r3,r0,65520    ; -16
        add  r4,r0,3
        add  r2,r0,1
        jcc  eq,r4,r4,a1    ; 3 == 3: taken
        add  r2,r0,0
a1:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  eq,r3,r4,a2    ; not taken
        add  r2,r0,0
a2:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  ne,r3,r4,a3    ; taken
        add  r2,r0,0
a3:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  ne,r4,r4,a4    ; not taken
        add  r2,r0,0
a4:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  lt,r3,r4,a5    ; -16 < 3 (signed): taken
        add  r2,r0,0
a5:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  lt,r4,r3,a6    ; 3 < -16: not taken
        add  r2,r0,0
a6:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  gte,r4,r3,a7   ; 3 >= -16: taken
        add  r2,r0,0
a7:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  gte,r3,r4,a8   ; -16 >= 3: not taken
        add  r2,r0,0
a8:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  ltu,r4,r3,a9   ; 3 < 65520 (unsigned): taken
        add  r2,r0,0
a9:     jmp  r1,r0,print
        add  r2,r0,1
        jcc  ltu,r3,r4,a10  ; not taken
        add  r2,r0,0
a10:    jmp  r1,r0,print
        add  r2,r0,1
        jcc  gteu,r3,r4,a11 ; 65520 >= 3: taken
        add  r2,r0,0
a11:    jmp  r1,r0,print
        add  r2,r0,1
        jcc  gteu,r4,r3,a12 ; not taken
        add  r2,r0,0
a12:    jmp  r1,r0,print
        add  r7,r0,10       ; exit
        sys
print:                      ; subroutine: print r2 and a newline, return via r1
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        jmp  r0,r1,0
