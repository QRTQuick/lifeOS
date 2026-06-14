[bits 32]
global _start
_start:
[extern main] ; Define calling point. Must have same name as 'main' in kernel.c
call main      ; Calls the C function
jmp $          ; Hang if kernel returns
