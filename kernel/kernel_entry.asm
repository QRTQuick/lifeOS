[bits 32]
[extern main] ; Define calling point. Must have same name as 'main' in kernel.c
call main      ; Calls the C function
jmp $          ; Hang if kernel returns
