#include "../include/vga.h"
#include "../include/ports.h"
#include "../include/libc.h"

static int cursor_x = 0;
static int cursor_y = 0;

void vga_init() {
    cursor_x = 0;
    cursor_y = 0;
}

void vga_set_cursor_offset(int offset) {
    offset /= 2;
    port_byte_out(REG_SCREEN_CTRL, 14);
    port_byte_out(REG_SCREEN_DATA, (uint8_t)(offset >> 8));
    port_byte_out(REG_SCREEN_CTRL, 15);
    port_byte_out(REG_SCREEN_DATA, (uint8_t)(offset & 0xff));
}

int vga_get_cursor_offset() {
    port_byte_out(REG_SCREEN_CTRL, 14);
    int offset = port_byte_in(REG_SCREEN_DATA) << 8;
    port_byte_out(REG_SCREEN_CTRL, 15);
    offset += port_byte_in(REG_SCREEN_DATA);
    return offset * 2;
}

void vga_clear_screen() {
    uint8_t *video_memory = (uint8_t*)VIDEO_ADDRESS;
    for (int i = 0; i < MAX_ROWS * MAX_COLS; i++) {
        video_memory[i*2] = ' ';
        video_memory[i*2+1] = WHITE_ON_BLACK;
    }
    cursor_x = 0;
    cursor_y = 0;
    vga_set_cursor_offset(0);
}

void vga_print_at(char *message, int col, int row) {
    int offset;
    if (col >= 0 && row >= 0) {
        offset = (row * MAX_COLS + col) * 2;
    } else {
        offset = vga_get_cursor_offset();
    }

    int i = 0;
    while (message[i] != 0) {
        if (message[i] == '\n') {
            row = offset / (2 * MAX_COLS);
            offset = (row + 1) * MAX_COLS * 2;
        } else if (message[i] == '\r') {
            row = offset / (2 * MAX_COLS);
            offset = row * MAX_COLS * 2;
        } else if (message[i] == '\b') {
            if (offset > 0) {
                offset -= 2;
                uint8_t *video_memory = (uint8_t*)VIDEO_ADDRESS;
                video_memory[offset] = ' ';
                video_memory[offset+1] = WHITE_ON_BLACK;
            }
        } else {
            uint8_t *video_memory = (uint8_t*)VIDEO_ADDRESS;
            video_memory[offset] = message[i];
            video_memory[offset+1] = WHITE_ON_BLACK;
            offset += 2;
        }
        
        if (offset >= MAX_ROWS * MAX_COLS * 2) {
            vga_scroll();
            offset -= MAX_COLS * 2;
        }
        i++;
    }
    vga_set_cursor_offset(offset);
}

void vga_print(char *message) {
    vga_print_at(message, -1, -1);
}

void vga_scroll() {
    uint8_t *video_memory = (uint8_t*)VIDEO_ADDRESS;
    for (int i = 1; i < MAX_ROWS; i++) {
        memcpy(video_memory + (i-1)*MAX_COLS*2, video_memory + i*MAX_COLS*2, MAX_COLS*2);
    }
    for (int i = 0; i < MAX_COLS; i++) {
        video_memory[(MAX_ROWS-1)*MAX_COLS*2 + i*2] = ' ';
        video_memory[(MAX_ROWS-1)*MAX_COLS*2 + i*2 + 1] = WHITE_ON_BLACK;
    }
}
