#include "../include/libc.h"

void memcpy(uint8_t *dest, uint8_t *src, int n) {
    for (int i = 0; i < n; i++) {
        *(dest + i) = *(src + i);
    }
}

void memset(uint8_t *dest, uint8_t val, int n) {
    for (int i = 0; i < n; i++) {
        *(dest + i) = val;
    }
}

int strlen(char *s) {
    int i = 0;
    while (s[i] != '\0') i++;
    return i;
}

void reverse(char *s) {
    int i, j;
    char c;
    for (i = 0, j = strlen(s)-1; i < j; i++, j--) {
        c = s[i];
        s[i] = s[j];
        s[j] = c;
    }
}

void itoa(int n, char *str) {
    int i, sign;
    if ((sign = n) < 0) n = -n;
    i = 0;
    do {
        str[i++] = n % 10 + '0';
    } while ((n /= 10) > 0);
    if (sign < 0) str[i++] = '-';
    str[i] = '\0';
    reverse(str);
}

int strcmp(char *s1, char *s2) {
    int i;
    for (i = 0; s1[i] == s2[i]; i++) {
        if (s1[i] == '\0') return 0;
    }
    return s1[i] - s2[i];
}

void strcpy(char *dest, char *src) {
    int i = 0;
    while (src[i] != '\0') {
        dest[i] = src[i];
        i++;
    }
    dest[i] = '\0';
}

void strcat(char *dest, char *src) {
    int i = strlen(dest);
    int j = 0;
    while (src[j] != '\0') {
        dest[i++] = src[j++];
    }
    dest[i] = '\0';
}

char *strrchr(char *s, int c) {
    char *last = 0;
    int i = 0;
    while (s[i] != '\0') {
        if (s[i] == (char)c) {
            last = &s[i];
        }
        i++;
    }
    if (c == '\0') {
        return &s[i];
    }
    return last;
}
