#include "../include/ata.h"
#include "../include/ports.h"

void ata_wait_bsy() {
    while (port_byte_in(0x1F7) & 0x80);
}

void ata_wait_drq() {
    while (!(port_byte_in(0x1F7) & 0x08));
}

void ata_read_sectors(uint32_t lba, uint8_t count, uint8_t *buffer) {
    ata_wait_bsy();
    port_byte_out(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    port_byte_out(0x1F2, count);
    port_byte_out(0x1F3, (uint8_t)lba);
    port_byte_out(0x1F4, (uint8_t)(lba >> 8));
    port_byte_out(0x1F5, (uint8_t)(lba >> 16));
    port_byte_out(0x1F7, 0x20);

    uint16_t *ptr = (uint16_t*)buffer;
    for (int i = 0; i < count; i++) {
        ata_wait_bsy();
        ata_wait_drq();
        for (int j = 0; j < 256; j++) {
            *ptr = port_word_in(0x1F0);
            ptr++;
        }
    }
}

void ata_write_sectors(uint32_t lba, uint8_t count, uint8_t *buffer) {
    ata_wait_bsy();
    port_byte_out(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    port_byte_out(0x1F2, count);
    port_byte_out(0x1F3, (uint8_t)lba);
    port_byte_out(0x1F4, (uint8_t)(lba >> 8));
    port_byte_out(0x1F5, (uint8_t)(lba >> 16));
    port_byte_out(0x1F7, 0x30);

    uint16_t *ptr = (uint16_t*)buffer;
    for (int i = 0; i < count; i++) {
        ata_wait_bsy();
        ata_wait_drq();
        for (int j = 0; j < 256; j++) {
            port_word_out(0x1F0, *ptr);
            ptr++;
        }
    }
}
