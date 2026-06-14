[bits 16]
disk_load:
    pusha
    push dx

    mov ah, 0x02 ; BIOS read sector function
    mov al, dh   ; Number of sectors to read
    mov cl, 0x02 ; Start from sector 2 (sector 1 is boot sector)
    mov ch, 0x00 ; Cylinder 0
    mov dh, 0x00 ; Head 0

    ; bx contains the target address (KERNEL_OFFSET)
    int 0x13
    jc disk_error

    pop dx
    cmp al, dh    ; BIOS sets AL to sectors read
    jne disk_error
    popa
    ret

disk_error:
    mov bx, DISK_ERROR_MSG
    call print_string
    jmp $

DISK_ERROR_MSG db "Disk read error!", 0
