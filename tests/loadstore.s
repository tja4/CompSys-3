; Tests ld/st in both forms: (a+b) with two registers and (a+i) with a constant.
start:
        add  r5,r0,1000     ; base address
        add  r6,r0,2        ; offset in a register
        add  r3,r0,65520    ; value -16
        add  r4,r0,1234     ; value 1234
        st   r4,(r5+r6)     ; Mem[1002] = 1234   (register form)
        ld   r2,(r5+r6)     ; r2 = Mem[1002]
        jmp  r1,r0,print
        st   r3,(r5+7)      ; Mem[1007] = -16    (constant form)
        ld   r2,(r5+7)
        jmp  r1,r0,print
        ld   r2,(r0+1002)   ; same cell, address only from the constant
        jmp  r1,r0,print
        add  r8,r0,1007
        ld   r2,(r8+r0)     ; same cell as Mem[1007], other register combination
        jmp  r1,r0,print
        st   r0,(r5+r6)     ; st r0 stores 0 (must NOT be skipped like writes to r0)
        ld   r2,(r5+r6)
        jmp  r1,r0,print
        ld   r2,(r5+r0)     ; a cell never written: 0
        jmp  r1,r0,print
        add  r7,r0,10       ; exit
        sys
print:                      ; subroutine: print r2 and a newline, return via r1
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        jmp  r0,r1,0
