#ifndef AUTH_H
#define AUTH_H

#include <stdint.h>

typedef struct {
    char username[32];
    char password[32];
    uint8_t used;
} user_t;

void auth_init();
int auth_login(char *username, char *password);
int auth_register(char *username, char *password);
char* auth_get_current_user();
void auth_logout();

#endif
