; 16-bit real mode print function
print_string:
    pusha
.loop:
    mov al, [bx]
    cmp al, 0
    je .done
    mov ah, 0x0e
    int 0x10
    add bx, 1
    jmp .loop
.done:
    popa
    ret

; 32-bit protected mode print function
[bits 32]
VIDEO_MEMORY equ 0xb8000
WHITE_ON_BLACK equ 0x0f

print_string_pm:
    pusha
    mov edx, VIDEO_MEMORY
.loop_pm:
    mov al, [ebx]
    mov ah, WHITE_ON_BLACK
    cmp al, 0
    je .done_pm
    mov [edx], ax
    add ebx, 1
    add edx, 2
    jmp .loop_pm
.done_pm:
    popa
    ret
