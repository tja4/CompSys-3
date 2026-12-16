; Tests that r0 always reads as 0, even after instructions try to write to it.
start:
        add  r4,r0,5
        add  r0,r4,r4       ; write to r0 (register form): ignored
        add  r2,r0,0
        jmp  r1,r0,print
        add  r0,r0,77       ; write to r0 (constant form): ignored
        add  r2,r0,0
        jmp  r1,r0,print
        add  r5,r0,1000
        st   r4,(r5+0)
        ld   r0,(r5+0)      ; load into r0: ignored
        add  r2,r0,0
        jmp  r1,r0,print
        add  r7,r0,10       ; exit
        sys
print:                      ; subroutine: print r2 and a newline, return via r1
        add  r7,r0,11
        sys
        add  r7,r0,12
        sys
        jmp  r0,r1,0
