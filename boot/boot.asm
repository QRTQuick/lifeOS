; LifeOS Bootloader - Stage 1
; Written in NASM Assembly

[org 0x7c00]
KERNEL_OFFSET equ 0x1000

    mov [BOOT_DRIVE], dl ; BIOS stores boot drive in DL

    mov bp, 0x9000
    mov sp, bp

    mov bx, MSG_LOADING
    call print_string

    call load_kernel
    call switch_to_pm
    jmp $ ; Should never reach here

%include "boot/print.asm"
%include "boot/gdt.asm"
%include "boot/switch_to_pm.asm"
%include "boot/disk.asm"

[bits 16]
load_kernel:
    mov bx, MSG_LOAD_KERNEL
    call print_string

    mov bx, KERNEL_OFFSET
    mov dh, 80           ; Load 80 sectors (adjust as needed)
    mov dl, [BOOT_DRIVE]
    call disk_load
    ret

[bits 32]
BEGIN_PM:
    mov ebx, MSG_PROT_MODE
    call print_string_pm
    call KERNEL_OFFSET   ; Jump to kernel
    jmp $

; Data
BOOT_DRIVE      db 0
MSG_LOADING     db "Loading LifeOS...", 0
MSG_LOAD_KERNEL db "Loading kernel into memory...", 0
MSG_PROT_MODE   db "Successfully landed in 32-bit Protected Mode", 0

; Padding and magic number
times 510-($-$$) db 0
dw 0xaa55
