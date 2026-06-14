#include "../include/kernel.h"
#include "../include/vga.h"
#include "../include/gdt.h"
#include "../include/idt.h"
#include "../include/keyboard.h"
#include "../include/timer.h"
#include "../include/shell.h"
#include "../include/fs.h"
#include "../include/auth.h"

void main() {
    // Initialize VGA driver
    vga_init();
    vga_clear_screen();
    vga_print("LifeOS Kernel Initializing...\n");

    // Initialize GDT and IDT
    gdt_init();
    vga_print("GDT Initialized.\n");
    
    idt_init();
    vga_print("IDT Initialized.\n");

    // Initialize Keyboard
    keyboard_init();
    vga_print("Keyboard Initialized.\n");

    // Initialize Timer (PIT)
    timer_init(50); // 50Hz
    vga_print("Timer Initialized.\n");

    // Initialize Filesystem
    fs_init();
    vga_print("Filesystem Initialized.\n");

    // Initialize Auth
    auth_init();
    vga_print("Auth Initialized.\n");

    vga_print("LifeOS Kernel Ready.\n");
    
    // Start Shell
    shell_init();
}
