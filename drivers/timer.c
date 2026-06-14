#include "../include/timer.h"
#include "../include/ports.h"
#include "../include/vga.h"

static uint32_t tick = 0;

void timer_callback(registers_t regs) {
    tick++;
}

void timer_init(uint32_t frequency) {
    register_interrupt_handler(32, timer_callback);

    uint32_t divisor = 1193180 / frequency;

    port_byte_out(0x43, 0x36);
    port_byte_out(0x40, (uint8_t)(divisor & 0xFF));
    port_byte_out(0x40, (uint8_t)((divisor >> 8) & 0xFF));
}

uint32_t get_ticks() {
    return tick;
}

void sleep(uint32_t ticks) {
    uint32_t start_tick = tick;
    while (tick < start_tick + ticks);
}
