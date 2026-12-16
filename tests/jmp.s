; Tests jmp d,a,i: the return address saved in d, jumps through a register,
; and jumps with d = r0 (no address saved).
start:
        jmp  r1,r0,sub1     ; call sub1, return address in r1
        add  r2,r0,111      ; we come back here
        jmp  r1,r0,print
        add  r9,r0,skip
        jmp  r0,r9,0        ; jump to the address in r9 (d = r0: nothing saved)
        add  r2,r0,999      ; must be skipped
        jmp  r1,r0,print
skip:   add  r9,r0,skip2
        jmp  r0,r9,2        ; jump to address in r9 plus constant 2
        add  r2,r0,998      ; must be skipped (2 cells)
skip2:  add  r2,r0,222
        jmp  r1,r0,print
        jmp  r5,r0,there    ; save return address in r5, check its value
there:  add  r2,r5,0        ; r2 = address just after the jmp = address of 'there'
        jmp  r1,r0,print
        add  r7,r0,10       ; exit
        sys
sub1:   add  r2,r0,7
        jmp  r6,r0,print2
        jmp  r0,r1,0        ; return
print2: add  r7,r0,11       ; second print routine (returns via r6)
        sys
        add  r7,r0,12
        sys
        jmp  r0,r6,0
print:                      ; subroutine: print r2 and a newline, return via r1
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        jmp  r0,r1,0
