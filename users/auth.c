#include "../include/auth.h"
#include "../include/fs.h"
#include "../include/libc.h"
#include "../include/vga.h"

#define MAX_USERS 16

static user_t users[MAX_USERS];
static char current_user[32] = {0};

void auth_init() {
    // Read user table from file ".users"
    if (fs_read(".users", (uint8_t*)users) != 0) {
        memset((uint8_t*)users, 0, sizeof(users));
        fs_create(".users");
        fs_write(".users", (uint8_t*)users, sizeof(users));
    }
}

int auth_has_users() {
    for (int i = 0; i < MAX_USERS; i++) {
        if (users[i].used) {
            return 1;
        }
    }
    return 0;
}

int auth_login(char *username, char *password) {
    for (int i = 0; i < MAX_USERS; i++) {
        if (users[i].used && strcmp(users[i].username, username) == 0) {
            if (strcmp(users[i].password, password) == 0) {
                strcpy(current_user, username);
                return 0;
            }
        }
    }
    return -1;
}

int auth_register(char *username, char *password, int is_admin) {
    // Check if user already exists
    if (auth_user_exists(username)) {
        return -1;
    }
    
    // Find an empty slot
    for (int i = 0; i < MAX_USERS; i++) {
        if (!users[i].used) {
            strcpy(users[i].username, username);
            strcpy(users[i].password, password);
            users[i].used = 1;
            users[i].is_admin = is_admin;
            // Persist
            fs_write(".users", (uint8_t*)users, sizeof(users));
            return 0;
        }
    }
    return -2; // Table full
}

char* auth_get_current_user() {
    return current_user;
}

int auth_is_current_user_admin() {
    for (int i = 0; i < MAX_USERS; i++) {
        if (users[i].used && strcmp(users[i].username, current_user) == 0) {
            return users[i].is_admin;
        }
    }
    return 0;
}

void auth_logout() {
    memset((uint8_t*)current_user, 0, 32);
}

int auth_user_exists(char *username) {
    for (int i = 0; i < MAX_USERS; i++) {
        if (users[i].used && strcmp(users[i].username, username) == 0) {
            return 1;
        }
    }
    return 0;
}

int auth_delete_user(char *username) {
    // Can't delete self
    if (strcmp(current_user, username) == 0) {
        return -2;
    }
    for (int i = 0; i < MAX_USERS; i++) {
        if (users[i].used && strcmp(users[i].username, username) == 0) {
            users[i].used = 0;
            memset(users[i].username, 0, 32);
            memset(users[i].password, 0, 32);
            users[i].is_admin = 0;
            // Persist
            fs_write(".users", (uint8_t*)users, sizeof(users));
            return 0;
        }
    }
    return -1; // Not found
}

int auth_change_password(char *username, char *new_password) {
    for (int i = 0; i < MAX_USERS; i++) {
        if (users[i].used && strcmp(users[i].username, username) == 0) {
            strcpy(users[i].password, new_password);
            // Persist
            fs_write(".users", (uint8_t*)users, sizeof(users));
            return 0;
        }
    }
    return -1; // Not found
}

void auth_list_users() {
    vga_print("Users in LifeOS:\n");
    for (int i = 0; i < MAX_USERS; i++) {
        if (users[i].used) {
            vga_print("- ");
            vga_print(users[i].username);
            if (users[i].is_admin) {
                vga_print(" (Administrator)");
            } else {
                vga_print(" (User)");
            }
            vga_print("\n");
        }
    }
}
