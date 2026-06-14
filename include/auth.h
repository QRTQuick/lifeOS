#ifndef AUTH_H
#define AUTH_H

#include <stdint.h>

typedef struct {
    char username[32];
    char password[32];
    uint8_t used;
    uint8_t is_admin;
} user_t;

void auth_init();
int auth_has_users();
int auth_login(char *username, char *password);
int auth_register(char *username, char *password, int is_admin);
char* auth_get_current_user();
int auth_is_current_user_admin();
void auth_logout();
int auth_user_exists(char *username);
int auth_delete_user(char *username);
int auth_change_password(char *username, char *new_password);
void auth_list_users();

#endif
