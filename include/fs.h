#ifndef FS_H
#define FS_H

#include <stdint.h>

#define MAX_FILES 64
#define MAX_FILENAME 128
#define SECTOR_SIZE 512

typedef struct {
    char name[MAX_FILENAME];
    uint32_t start_sector;
    uint32_t size;
    uint8_t used;
    uint8_t is_dir;
} file_entry_t;

void fs_init();
void fs_list();
int fs_create(char *name);
int fs_write(char *name, uint8_t *data, uint32_t size);
int fs_read(char *name, uint8_t *buffer);
int fs_delete(char *name);
int fs_rename(char *old_name, char *new_name);
int fs_mkdir(char *name);
void fs_cd(char *name);
char* fs_pwd();

#endif
