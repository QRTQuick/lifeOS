#ifndef KEYBOARD_H
#define KEYBOARD_H

#include <stdint.h>
#include "idt.h"

void keyboard_init();
void keyboard_callback(registers_t regs);
char get_last_char();
void clear_last_char();

#endif
