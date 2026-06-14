#ifndef LIBC_H
#define LIBC_H

#include <stdint.h>
#include <stddef.h>

void memcpy(uint8_t *dest, uint8_t *src, int n);
void memset(uint8_t *dest, uint8_t val, int n);
int strlen(char *s);
void reverse(char *s);
void itoa(int n, char *str);
int strcmp(char *s1, char *s2);
void strcpy(char *dest, char *src);
void strcat(char *dest, char *src);
char *strrchr(char *s, int c);

#endif
