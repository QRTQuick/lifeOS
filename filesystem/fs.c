#include "../include/fs.h"
#include "../include/ata.h"
#include "../include/libc.h"
#include "../include/vga.h"

#define FS_START_SECTOR 100
#define METADATA_SECTOR 99

static file_entry_t file_table[MAX_FILES];

void fs_init() {
    ata_read_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
    // If first file has null name and not used, it might be uninitialized
    if (file_table[0].used == 0 && file_table[0].name[0] == 0) {
        memset((uint8_t*)file_table, 0, sizeof(file_table));
        ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
    }
}

void fs_list() {
    vga_print("Files:\n");
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used) {
            vga_print("- ");
            vga_print(file_table[i].name);
            vga_print(" (");
            char size_str[10];
            itoa(file_table[i].size, size_str);
            vga_print(size_str);
            vga_print(" bytes)\n");
        }
    }
}

int fs_create(char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, name) == 0) return -1;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_table[i].used) {
            strcpy(file_table[i].name, name);
            file_table[i].used = 1;
            file_table[i].size = 0;
            file_table[i].start_sector = FS_START_SECTOR + (i * 10); // Simple fixed allocation
            ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
            return 0;
        }
    }
    return -1;
}

int fs_write(char *name, uint8_t *data, uint32_t size) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, name) == 0) {
            file_table[i].size = size;
            uint8_t sectors = (size / SECTOR_SIZE) + 1;
            ata_write_sectors(file_table[i].start_sector, sectors, data);
            ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
            return 0;
        }
    }
    return -1;
}

int fs_read(char *name, uint8_t *buffer) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, name) == 0) {
            uint8_t sectors = (file_table[i].size / SECTOR_SIZE) + 1;
            ata_read_sectors(file_table[i].start_sector, sectors, buffer);
            buffer[file_table[i].size] = '\0';
            return 0;
        }
    }
    return -1;
}

int fs_delete(char *name) {
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, name) == 0) {
            file_table[i].used = 0;
            memset((uint8_t*)file_table[i].name, 0, MAX_FILENAME);
            ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
            return 0;
        }
    }
    return -1;
}
