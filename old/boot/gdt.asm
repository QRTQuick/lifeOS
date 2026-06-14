; Global Descriptor Table
gdt_start:
    dd 0x0 ; null descriptor
    dd 0x0

gdt_code: ; code segment descriptor
    dw 0xffff    ; limit (bits 0-15)
    dw 0x0       ; base (bits 0-15)
    db 0x0       ; base (bits 16-23)
    db 10011010b ; flags (8 bits)
    db 11001111b ; flags (4 bits) + limit (bits 16-19)
    db 0x0       ; base (bits 24-31)

gdt_data: ; data segment descriptor
    dw 0xffff    ; limit (bits 0-15)
    dw 0x0       ; base (bits 0-15)
    db 0x0       ; base (bits 16-23)
    db 10010010b ; flags (8 bits)
    db 11001111b ; flags (4 bits) + limit (bits 16-19)
    db 0x0       ; base (bits 24-31)

gdt_end:

gdt_descriptor:
    dw gdt_end - gdt_start - 1 ; size
    dd gdt_start               ; address

CODE_SEG equ gdt_code - gdt_start
DATA_SEG equ gdt_data - gdt_start
