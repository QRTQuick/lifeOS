#include "../include/auth.h"
#include "../include/fs.h"
#include "../include/libc.h"

static user_t users[10];
static char current_user[32] = {0};

void auth_init() {
    if (fs_read(".users", (uint8_t*)users) != 0) {
        memset((uint8_t*)users, 0, sizeof(users));
        fs_create(".users");
        fs_write(".users", (uint8_t*)users, sizeof(users));
    }
}

int auth_login(char *username, char *password) {
    for (int i = 0; i < 10; i++) {
        if (users[i].used && strcmp(users[i].username, username) == 0 && strcmp(users[i].password, password) == 0) {
            strcpy(current_user, username);
            return 0;
        }
    }
    return -1;
}

int auth_register(char *username, char *password) {
    for (int i = 0; i < 10; i++) {
        if (!users[i].used) {
            strcpy(users[i].username, username);
            strcpy(users[i].password, password);
            users[i].used = 1;
            fs_write(".users", (uint8_t*)users, sizeof(users));
            return 0;
        }
    }
    return -1;
}

char* auth_get_current_user() {
    return current_user;
}

void auth_logout() {
    memset((uint8_t*)current_user, 0, 32);
}
