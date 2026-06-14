#include "../include/shell.h"
#include "../include/vga.h"
#include "../include/keyboard.h"
#include "../include/libc.h"
#include "../include/timer.h"
#include "../include/rtc.h"
#include "../include/auth.h"
#include "../include/fs.h"
#include "../include/ports.h"

#define MAX_INPUT_SIZE 256

static char input_buffer[MAX_INPUT_SIZE];
static int input_index = 0;

static void readline(char *buffer, int max_size, int mask_password) {
    int index = 0;
    memset((uint8_t*)buffer, 0, max_size);
    while (1) {
        char c = get_last_char();
        if (c != 0) {
            if (c == '\n') {
                vga_print("\n");
                buffer[index] = '\0';
                clear_last_char();
                break;
            } else if (c == 0x0E) { // Backspace
                if (index > 0) {
                    index--;
                    buffer[index] = '\0';
                    vga_print("\b");
                }
            } else {
                if (index < max_size - 1) {
                    buffer[index++] = c;
                    if (mask_password) {
                        vga_print("*");
                    } else {
                        char s[2] = {c, 0};
                        vga_print(s);
                    }
                }
            }
            clear_last_char();
        }
    }
}

static void command_edit(char *filename) {
    if (strlen(filename) == 0) {
        vga_print("Usage: edit <filename>\n");
        return;
    }
    
    // Create file if it doesn't exist
    fs_create(filename);
    
    vga_clear_screen();
    vga_print("--- LifeOS Text Editor: ");
    vga_print(filename);
    vga_print(" ---\n");
    vga_print("Type your text. Type ':save' on a new line to save and exit.\n");
    vga_print("------------------------------------------------------------\n");
    
    static char edit_buffer[4096];
    memset((uint8_t*)edit_buffer, 0, sizeof(edit_buffer));
    
    fs_read(filename, (uint8_t*)edit_buffer);
    if (strlen(edit_buffer) > 0) {
        vga_print(edit_buffer);
    }
    
    char line[256];
    while (1) {
        readline(line, 256, 0);
        if (strcmp(line, ":save") == 0) {
            if (fs_write(filename, (uint8_t*)edit_buffer, strlen(edit_buffer)) == 0) {
                vga_print("\nFile saved successfully!\n");
            } else {
                vga_print("\nError saving file!\n");
            }
            sleep(50);
            vga_clear_screen();
            break;
        }
        
        if (strlen(edit_buffer) + strlen(line) + 2 < sizeof(edit_buffer)) {
            strcat(edit_buffer, line);
            strcat(edit_buffer, "\n");
        } else {
            vga_print("Buffer full!\n");
        }
    }
}

static void parse_args(char *input, char *cmd, char *arg1, char *arg2) {
    memset((uint8_t*)cmd, 0, 64);
    memset((uint8_t*)arg1, 0, 64);
    memset((uint8_t*)arg2, 0, 64);
    
    int i = 0;
    int j = 0;
    
    // Skip leading spaces
    while (input[i] == ' ') i++;
    
    // Copy command
    while (input[i] != '\0' && input[i] != ' ') {
        if (j < 63) {
            cmd[j++] = input[i];
        }
        i++;
    }
    cmd[j] = '\0';
    
    // Skip spaces
    while (input[i] == ' ') i++;
    
    // Copy arg1
    j = 0;
    while (input[i] != '\0' && input[i] != ' ') {
        if (j < 63) {
            arg1[j++] = input[i];
        }
        i++;
    }
    arg1[j] = '\0';
    
    // Skip spaces
    while (input[i] == ' ') i++;
    
    // Copy arg2
    j = 0;
    while (input[i] != '\0' && input[i] != ' ') {
        if (j < 63) {
            arg2[j++] = input[i];
        }
        i++;
    }
    arg2[j] = '\0';
}

void shell_login() {
    char username[32];
    char password[32];
    char confirm[32];
    
    while (1) {
        if (!auth_has_users()) {
            vga_print("\nCreate Administrator Account\n");
            vga_print("Username: ");
            readline(username, 32, 0);
            if (strlen(username) == 0) {
                vga_print("Username cannot be empty!\n");
                continue;
            }
            
            vga_print("Password: ");
            readline(password, 32, 1);
            
            vga_print("Confirm Password: ");
            readline(confirm, 32, 1);
            
            if (strcmp(password, confirm) != 0) {
                vga_print("Passwords do not match! Try again.\n");
                continue;
            }
            
            if (auth_register(username, password, 1) == 0) {
                vga_print("Administrator Account Created.\n");
            } else {
                vga_print("Failed to create account. Try again.\n");
                continue;
            }
        }
        
        vga_print("\nLifeOS Login\nUsername: ");
        readline(username, 32, 0);
        
        vga_print("Password: ");
        readline(password, 32, 1);
        
        if (auth_login(username, password) == 0) {
            vga_print("Logged in successfully.\n");
            break;
        } else {
            vga_print("Invalid Username or Password!\n");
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
                vga_print("\b");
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
    char cmd[64];
    char arg1[64];
    char arg2[64];
    
    parse_args(input, cmd, arg1, arg2);
    
    if (strlen(cmd) == 0) return;
    
    if (strcmp(cmd, "help") == 0) {
        vga_print("System commands:\n");
        vga_print("  help, clear, reboot, shutdown, version, time, date, uptime, about, whoami, logout\n");
        vga_print("User Management commands (Admin only):\n");
        vga_print("  adduser, deluser, passwd, users\n");
        vga_print("Filesystem commands:\n");
        vga_print("  ls, create, edit, cat, delete, rename, mkdir, cd, pwd\n");
        vga_print("Diagnostics commands:\n");
        vga_print("  meminfo, cpuinfo, diskinfo\n");
    } else if (strcmp(cmd, "clear") == 0) {
        vga_clear_screen();
    } else if (strcmp(cmd, "reboot") == 0) {
        vga_print("Rebooting...\n");
        port_byte_out(0x64, 0xFE);
    } else if (strcmp(cmd, "shutdown") == 0) {
        vga_print("Shutting down LifeOS...\n");
        port_word_out(0x604, 0x2000);  // QEMU ACPI Shutdown
        port_word_out(0xB004, 0x2000); // Bochs Shutdown
        while (1) {
            __asm__ __volatile__("cli\nhlt");
        }
    } else if (strcmp(cmd, "version") == 0) {
        vga_print("LifeOS v1.0 (32-bit Protected Mode)\n");
    } else if (strcmp(cmd, "time") == 0) {
        char time_str[20];
        rtc_get_time_str(time_str);
        vga_print("Current Time: ");
        vga_print(time_str);
        vga_print("\n");
    } else if (strcmp(cmd, "date") == 0) {
        char date_str[20];
        rtc_get_date_str(date_str);
        vga_print("Current Date: ");
        vga_print(date_str);
        vga_print("\n");
    } else if (strcmp(cmd, "uptime") == 0) {
        uint32_t total_seconds = get_ticks() / 50;
        uint32_t hours = total_seconds / 3600;
        uint32_t minutes = (total_seconds % 3600) / 60;
        uint32_t seconds = total_seconds % 60;
        
        char h_str[10], m_str[10], s_str[10];
        itoa(hours, h_str);
        itoa(minutes, m_str);
        itoa(seconds, s_str);
        
        vga_print("Uptime: ");
        vga_print(h_str);
        vga_print("h ");
        vga_print(m_str);
        vga_print("m ");
        vga_print(s_str);
        vga_print("s\n");
    } else if (strcmp(cmd, "about") == 0) {
        vga_print(" _      _  __      _____  ____ \n");
        vga_print("| |    (_)/ *|* **|    *|/*** |\n");
        vga_print("| |    | | |_ /  *\\ | | |\\*__ \\\n");
        vga_print("| |___ | |  *|*  _/ |_| | ___) |\n");
        vga_print("|_____||_|_|  \\___|\\___/ |____/\n");
        vga_print("LifeOS\n\n");
        
        for (int loop = 0; loop < 3; loop++) {
            vga_print("Loading.\r");
            sleep(15);
            vga_print("Loading..\r");
            sleep(15);
            vga_print("Loading...\r");
            sleep(15);
            vga_print("Loading....\r");
            sleep(15);
        }
        vga_print("\n");
    } else if (strcmp(cmd, "whoami") == 0) {
        vga_print(auth_get_current_user());
        vga_print("\n");
    } else if (strcmp(cmd, "logout") == 0) {
        auth_logout();
        vga_clear_screen();
        shell_login();
    } else if (strcmp(cmd, "adduser") == 0) {
        if (!auth_is_current_user_admin()) {
            vga_print("Error: Only Administrator can use user management commands.\n");
            return;
        }
        if (strlen(arg1) == 0 || strlen(arg2) == 0) {
            vga_print("Usage: adduser <username> <password>\n");
            return;
        }
        vga_print("Make this user an Administrator? (y/n): ");
        char choice[10];
        readline(choice, 10, 0);
        int is_admin = (choice[0] == 'y' || choice[0] == 'Y');
        
        int res = auth_register(arg1, arg2, is_admin);
        if (res == 0) {
            vga_print("User '");
            vga_print(arg1);
            vga_print("' registered successfully.\n");
        } else if (res == -1) {
            vga_print("Error: User already exists.\n");
        } else {
            vga_print("Error: User table is full.\n");
        }
    } else if (strcmp(cmd, "deluser") == 0) {
        if (!auth_is_current_user_admin()) {
            vga_print("Error: Only Administrator can use user management commands.\n");
            return;
        }
        if (strlen(arg1) == 0) {
            vga_print("Usage: deluser <username>\n");
            return;
        }
        int res = auth_delete_user(arg1);
        if (res == 0) {
            vga_print("User '");
            vga_print(arg1);
            vga_print("' deleted successfully.\n");
        } else if (res == -2) {
            vga_print("Error: You cannot delete your own account.\n");
        } else {
            vga_print("Error: User not found.\n");
        }
    } else if (strcmp(cmd, "passwd") == 0) {
        if (!auth_is_current_user_admin()) {
            vga_print("Error: Only Administrator can use user management commands.\n");
            return;
        }
        if (strlen(arg1) == 0 || strlen(arg2) == 0) {
            vga_print("Usage: passwd <username> <new_password>\n");
            return;
        }
        int res = auth_change_password(arg1, arg2);
        if (res == 0) {
            vga_print("Password for '");
            vga_print(arg1);
            vga_print("' changed successfully.\n");
        } else {
            vga_print("Error: User not found.\n");
        }
    } else if (strcmp(cmd, "users") == 0) {
        if (!auth_is_current_user_admin()) {
            vga_print("Error: Only Administrator can use user management commands.\n");
            return;
        }
        auth_list_users();
    } else if (strcmp(cmd, "ls") == 0) {
        fs_list();
    } else if (strcmp(cmd, "create") == 0) {
        if (strlen(arg1) == 0) {
            vga_print("Usage: create <filename>\n");
            return;
        }
        int res = fs_create(arg1);
        if (res == 0) {
            vga_print("File '");
            vga_print(arg1);
            vga_print("' created successfully.\n");
        } else {
            vga_print("Error: File already exists or filesystem full.\n");
        }
    } else if (strcmp(cmd, "edit") == 0) {
        if (strlen(arg1) == 0) {
            vga_print("Usage: edit <filename>\n");
            return;
        }
        command_edit(arg1);
    } else if (strcmp(cmd, "cat") == 0) {
        if (strlen(arg1) == 0) {
            vga_print("Usage: cat <filename>\n");
            return;
        }
        static char cat_buffer[4096];
        memset((uint8_t*)cat_buffer, 0, sizeof(cat_buffer));
        int res = fs_read(arg1, (uint8_t*)cat_buffer);
        if (res == 0) {
            vga_print(cat_buffer);
            vga_print("\n");
        } else {
            vga_print("Error: File not found.\n");
        }
    } else if (strcmp(cmd, "delete") == 0) {
        if (strlen(arg1) == 0) {
            vga_print("Usage: delete <filename>\n");
            return;
        }
        int res = fs_delete(arg1);
        if (res == 0) {
            vga_print("Deleted successfully.\n");
        } else {
            vga_print("Error: File or directory not found.\n");
        }
    } else if (strcmp(cmd, "rename") == 0) {
        if (strlen(arg1) == 0 || strlen(arg2) == 0) {
            vga_print("Usage: rename <old_name> <new_name>\n");
            return;
        }
        int res = fs_rename(arg1, arg2);
        if (res == 0) {
            vga_print("Renamed successfully.\n");
        } else if (res == -2) {
            vga_print("Error: New name already exists.\n");
        } else {
            vga_print("Error: Old name not found.\n");
        }
    } else if (strcmp(cmd, "mkdir") == 0) {
        if (strlen(arg1) == 0) {
            vga_print("Usage: mkdir <dirname>\n");
            return;
        }
        int res = fs_mkdir(arg1);
        if (res == 0) {
            vga_print("Directory created successfully.\n");
        } else {
            vga_print("Error creating directory.\n");
        }
    } else if (strcmp(cmd, "cd") == 0) {
        if (strlen(arg1) == 0) {
            vga_print("Usage: cd <dirname>\n");
            return;
        }
        fs_cd(arg1);
    } else if (strcmp(cmd, "pwd") == 0) {
        vga_print(fs_pwd());
        vga_print("\n");
    } else if (strcmp(cmd, "meminfo") == 0) {
        vga_print("LifeOS Physical Memory Info:\n");
        vga_print("  Total RAM:   131072 KB (128 MB)\n");
        vga_print("  Kernel Size: 16 KB\n");
        vga_print("  Free Memory: 131056 KB (~128 MB)\n");
    } else if (strcmp(cmd, "cpuinfo") == 0) {
        char vendor[13];
        uint32_t ebx = 0, edx = 0, ecx = 0;
        __asm__ __volatile__(
            "cpuid"
            : "=b"(ebx), "=d"(edx), "=c"(ecx)
            : "a"(0)
        );
        *(uint32_t*)&vendor[0] = ebx;
        *(uint32_t*)&vendor[4] = edx;
        *(uint32_t*)&vendor[8] = ecx;
        vendor[12] = '\0';
        
        vga_print("LifeOS CPU Info:\n");
        vga_print("  Architecture: x86 (32-bit Protected Mode)\n");
        vga_print("  Vendor ID:    ");
        vga_print(vendor);
        vga_print("\n");
    } else if (strcmp(cmd, "diskinfo") == 0) {
        vga_print("LifeOS Disk Drive Info:\n");
        vga_print("  Primary Storage Controller: ATA IDE Master\n");
        vga_print("  Filesystem Type:            LifeOS VFS (Persistent)\n");
        vga_print("  VFS Start Sector:           100\n");
    } else {
        vga_print("Command not found.\nType \"help\" for available commands.\n");
    }
}
