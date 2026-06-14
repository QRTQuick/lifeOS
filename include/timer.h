#ifndef TIMER_H
#define TIMER_H

#include <stdint.h>
#include "idt.h"

void timer_init(uint32_t frequency);
void timer_callback(registers_t regs);
uint32_t get_ticks();
void sleep(uint32_t ticks);

#endif
