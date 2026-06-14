#include "../include/shell.h"
#include "../include/vga.h"
#include "../include/keyboard.h"
#include "../include/libc.h"
#include "../include/timer.h"
#include "../include/rtc.h"
#include "../include/auth.h"
#include "../include/fs.h"

#define MAX_INPUT_SIZE 256

static char input_buffer[MAX_INPUT_SIZE];
static int input_index = 0;

void shell_login() {
    char username[32];
    char password[32];
    
    while (1) {
        vga_print("\nLifeOS Login\nUsername: ");
        // Simplified input for login
        // In a real system, we'd wait for input properly
        // For this demo, we'll check if any user exists, if not, register admin
        if (auth_register("admin", "admin") == 0) {
            vga_print("Admin account created (admin/admin)\n");
        }
        
        if (auth_login("admin", "admin") == 0) {
            vga_print("Logged in as ");
            vga_print(auth_get_current_user());
            vga_print("\n");
            break;
        }
    }
}

void shell_init() {
    shell_login();
    vga_print("\nLifeOS v1.0\nType \"help\" for commands.\n> ");
    input_index = 0;
    memset((uint8_t*)input_buffer, 0, MAX_INPUT_SIZE);
    
    while(1) {
        shell_update();
    }
}

void shell_update() {
    char c = get_last_char();
    if (c != 0) {
        if (c == '\n') {
            vga_print("\n");
            execute_command(input_buffer);
            vga_print("> ");
            memset((uint8_t*)input_buffer, 0, MAX_INPUT_SIZE);
            input_index = 0;
        } else if (c == 0x0E) { // Backspace
            if (input_index > 0) {
                input_index--;
                input_buffer[input_index] = 0;
                // Simple backspace handling on screen
                vga_print("\b"); // Need to implement \b in vga_print or handle manually
            }
        } else {
            if (input_index < MAX_INPUT_SIZE - 1) {
                input_buffer[input_index++] = c;
                char s[2] = {c, 0};
                vga_print(s);
            }
        }
        clear_last_char();
    }
}

void execute_command(char *input) {
    if (strcmp(input, "help") == 0) {
        vga_print("Available commands:\n");
        vga_print("help, clear, version, time, date, about, reboot, ls, create, cat, delete, logout\n");
    } else if (strcmp(input, "ls") == 0) {
        fs_list();
    } else if (strcmp(input, "logout") == 0) {
        auth_logout();
        shell_login();
    } else if (strcmp(input, "clear") == 0) {
        vga_clear_screen();
    } else if (strcmp(input, "version") == 0) {
        vga_print("LifeOS v1.0.0 (32-bit Protected Mode)\n");
    } else if (strcmp(input, "time") == 0) {
        char time_str[20];
        rtc_get_time_str(time_str);
        vga_print("Current Time: ");
        vga_print(time_str);
        vga_print("\n");
    } else if (strcmp(input, "date") == 0) {
        char date_str[20];
        rtc_get_date_str(date_str);
        vga_print("Current Date: ");
        vga_print(date_str);
        vga_print("\n");
    } else if (strcmp(input, "about") == 0) {
        vga_print(" _      _  __      _____  ____ \n");
        vga_print("| |    (_)/ _| ___|  _  |/ ___|\n");
        vga_print("| |    | | |_ / _ \\ | | |\\___ \\\n");
        vga_print("| |___ | |  _|  __/ |_| | ___) |\n");
        vga_print("|_____||_|_|  \\___|\\___/ |____/\n\n");
        vga_print("LifeOS\n");
        for (int i = 0; i < 4; i++) {
            vga_print("Loading");
            for (int j = 0; j <= i; j++) vga_print(".");
            vga_print("\n");
            sleep(10);
        }
    } else if (strcmp(input, "reboot") == 0) {
        vga_print("Rebooting...\n");
        port_byte_out(0x64, 0xFE);
    } else if (strlen(input) > 0) {
        vga_print("Command not found.\nType \"help\" for available commands.\n");
    }
}
