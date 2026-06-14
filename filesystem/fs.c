#include "../include/fs.h"
#include "../include/ata.h"
#include "../include/libc.h"
#include "../include/vga.h"

#define FS_START_SECTOR 100
#define METADATA_SECTOR 99

static file_entry_t file_table[MAX_FILES];
static char current_dir[MAX_FILENAME] = "/";

static int is_direct_child(char *parent_dir, char *child_path) {
    int parent_len = strlen(parent_dir);
    for (int i = 0; i < parent_len; i++) {
        if (child_path[i] != parent_dir[i]) return 0;
    }
    char *remaining = child_path + parent_len;
    int rem_len = strlen(remaining);
    if (rem_len == 0) return 0;
    
    int slash_count = 0;
    for (int i = 0; i < rem_len; i++) {
        if (remaining[i] == '/') {
            if (i == rem_len - 1) {
                // Trailing slash is fine for a directory
            } else {
                slash_count++;
            }
        }
    }
    return (slash_count == 0);
}

static void resolve_path(char *dest, char *src) {
    if (src[0] == '/') {
        strcpy(dest, src);
    } else {
        strcpy(dest, current_dir);
        strcat(dest, src);
    }
}

void fs_init() {
    ata_read_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
    // If the table is not initialized (e.g. signature mismatch or blank sector), initialize it
    if (file_table[0].used == 0 && file_table[0].name[0] == 0) {
        memset((uint8_t*)file_table, 0, sizeof(file_table));
        ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
    }
    strcpy(current_dir, "/");
}

void fs_list() {
    vga_print("Contents of ");
    vga_print(current_dir);
    vga_print(":\n");
    int count = 0;
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && is_direct_child(current_dir, file_table[i].name)) {
            count++;
            if (file_table[i].is_dir) {
                vga_print("  [DIR]  ");
                char *name_part = file_table[i].name + strlen(current_dir);
                char clean_name[MAX_FILENAME];
                strcpy(clean_name, name_part);
                int len = strlen(clean_name);
                if (len > 1 && clean_name[len-1] == '/') {
                    clean_name[len-1] = '\0';
                }
                vga_print(clean_name);
                vga_print("\n");
            } else {
                vga_print("  [FILE] ");
                char *name_part = file_table[i].name + strlen(current_dir);
                vga_print(name_part);
                vga_print(" (");
                char size_str[10];
                itoa(file_table[i].size, size_str);
                vga_print(size_str);
                vga_print(" bytes)\n");
            }
        }
    }
    if (count == 0) {
        vga_print("  (empty)\n");
    }
}

int fs_create(char *name) {
    char abs_path[MAX_FILENAME];
    resolve_path(abs_path, name);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, abs_path) == 0) return -1;
    }
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_table[i].used) {
            strcpy(file_table[i].name, abs_path);
            file_table[i].used = 1;
            file_table[i].is_dir = 0;
            file_table[i].size = 0;
            file_table[i].start_sector = FS_START_SECTOR + (i * 20); // 20 sectors per file (10KB)
            ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
            return 0;
        }
    }
    return -1;
}

int fs_write(char *name, uint8_t *data, uint32_t size) {
    char abs_path[MAX_FILENAME];
    resolve_path(abs_path, name);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && !file_table[i].is_dir && strcmp(file_table[i].name, abs_path) == 0) {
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
    char abs_path[MAX_FILENAME];
    resolve_path(abs_path, name);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && !file_table[i].is_dir && strcmp(file_table[i].name, abs_path) == 0) {
            uint8_t sectors = (file_table[i].size / SECTOR_SIZE) + 1;
            ata_read_sectors(file_table[i].start_sector, sectors, buffer);
            buffer[file_table[i].size] = '\0';
            return 0;
        }
    }
    return -1;
}

int fs_delete(char *name) {
    char abs_path[MAX_FILENAME];
    resolve_path(abs_path, name);
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, abs_path) == 0) {
            file_table[i].used = 0;
            memset((uint8_t*)file_table[i].name, 0, MAX_FILENAME);
            ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
            return 0;
        }
    }
    return -1;
}

int fs_rename(char *old_name, char *new_name) {
    char abs_old[MAX_FILENAME];
    char abs_new[MAX_FILENAME];
    resolve_path(abs_old, old_name);
    resolve_path(abs_new, new_name);
    
    int index_old = -1;
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, abs_old) == 0) {
            index_old = i;
        }
        if (file_table[i].used && strcmp(file_table[i].name, abs_new) == 0) {
            return -2; // New name already exists
        }
    }
    if (index_old != -1) {
        strcpy(file_table[index_old].name, abs_new);
        ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
        return 0;
    }
    return -1; // Old name not found
}

int fs_mkdir(char *name) {
    char abs_path[MAX_FILENAME];
    resolve_path(abs_path, name);
    
    // Ensure trailing slash for directory path
    int len = strlen(abs_path);
    if (len > 0 && abs_path[len - 1] != '/') {
        strcat(abs_path, "/");
    }
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (file_table[i].used && strcmp(file_table[i].name, abs_path) == 0) return -1;
    }
    
    for (int i = 0; i < MAX_FILES; i++) {
        if (!file_table[i].used) {
            strcpy(file_table[i].name, abs_path);
            file_table[i].used = 1;
            file_table[i].is_dir = 1;
            file_table[i].size = 0;
            file_table[i].start_sector = 0; // Directories don't need sectors
            ata_write_sectors(METADATA_SECTOR, 1, (uint8_t*)file_table);
            return 0;
        }
    }
    return -1;
}

void fs_cd(char *path) {
    if (strcmp(path, "..") == 0) {
        if (strcmp(current_dir, "/") == 0) {
            return;
        }
        int len = strlen(current_dir);
        if (len > 1 && current_dir[len - 1] == '/') {
            current_dir[len - 1] = '\0';
        }
        char *last_slash = strrchr(current_dir, '/');
        if (last_slash != NULL) {
            *(last_slash + 1) = '\0';
        } else {
            strcpy(current_dir, "/");
        }
        return;
    }
    
    if (strcmp(path, ".") == 0) {
        return;
    }
    
    char target[MAX_FILENAME];
    resolve_path(target, path);
    
    int len = strlen(target);
    if (len > 0 && target[len - 1] != '/') {
        strcat(target, "/");
    }
    
    int found = 0;
    if (strcmp(target, "/") == 0) {
        found = 1;
    } else {
        for (int i = 0; i < MAX_FILES; i++) {
            if (file_table[i].used && file_table[i].is_dir && strcmp(file_table[i].name, target) == 0) {
                found = 1;
                break;
            }
        }
    }
    
    if (found) {
        strcpy(current_dir, target);
    } else {
        vga_print("Directory not found.\n");
    }
}

char* fs_pwd() {
    return current_dir;
}
