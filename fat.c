#include <stdio.h>
#include <errno.h>
#include <string.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>
#include <ctype.h>

#include "fat_structures.h"

void die(const char *msg) {
    fprintf(stderr, "%s\n", msg);
    exit(1);
}

void fs_read(int fd, size_t offset, void *buffer, size_t len) {
    FILE* f = fdopen(fd, "r");
    fseek(f, offset, 0);
    fread(buffer, len, 1, f);
}

void printLabel(int fd) {
    // Artemis expects this exact format
    // char *format_string = "The Label of the given FAT16 file system is: \"%.11s\"\n";
    char* label = malloc(12);
    struct boot_sector* boot = malloc(512);
    fs_read(fd, 0, boot, 512);
    memcpy(label, boot->label, 11);
    // null terminate the string
    label[11] = '\0';
    printf("The Label of the given FAT16 file system is: \"%.11s\"\n", label);
    uint16_t sector_size = GET_UNALIGNED_W(boot->sector_size);
    printf("Sector size: %d\n", sector_size);
    free(boot);
    free(label);
}

FAT_ENTRY *readFAT(int fd, struct boot_sector *boot) {
    FILE *f = fdopen(fd, "r");
    uint16_t sector_size = GET_UNALIGNED_W(boot->sector_size);
    uint64_t offset = boot->reserved * sector_size;
    printf("Offset: %d,  %04x\n", offset, offset);
    size_t amount_to_read = (sector_size * boot->fat_length); 
    FAT_ENTRY * entry_buf = malloc(amount_to_read);
    fs_read(fd, offset, entry_buf, amount_to_read);
    return entry_buf;
}

void initFatData(int fd, struct boot_sector *boot, FATData *fatData) {
    
}

void readFile(FATData *fatData, DIR_ENT *dir) {
    if (CHECKFLAGS(dir->attr, ATTR_DIR)) return;
    
    // Artemis expects this line
    puts("Reading file:");

    // TODO
}

void iterateDirectory(FATData *fatData, DIR_ENT *dir, int level) {
    if (!CHECKFLAGS(dir->attr, ATTR_DIR)) return;
    // TODO
}

void iterateRoot(FATData *fatData) {
    // TODO
}

void print_help(char *prog_name) {
    printf("Usage: %s FAT16_IMAGE_FILE\n", prog_name);
    fflush(stdout);
}

void print_menu() {
    // Artemis expects these exact lines
    puts("Type your command, then [enter]");
    puts("Available commands:");
    puts("l      Print label of FAT16_IMAGE_FILE");
    puts("i      Iterate file system and print the name of all directories/files");
    puts("f FILE Print content of FILE");
    puts("q      quit the program.");
    puts("b      output boot sector info on stdout.");
    fflush(stdout);
}


void boot_sector_to_str(int fd) {
    struct boot_sector* boot = malloc(512);
    fs_read(fd, 0, boot, 512);
    printf("\n=============================\nPrinting boot sector information\n");
    printf("Sector size: %d,   %04x\n", GET_UNALIGNED_W(boot->sector_size), GET_UNALIGNED_W(boot->sector_size));
    printf("Cluster size: %d, %04x\n", boot->cluster_size, boot->cluster_size);
    printf("Number of FATs: %d, %04x\n", boot->fats, boot->fats);
    printf("Dir Entries: %d, %04x\n", GET_UNALIGNED_W(boot->dir_entries), GET_UNALIGNED_W(boot->dir_entries));
    printf("Sector amount: %d, %04x\n", GET_UNALIGNED_W(boot->sectors), GET_UNALIGNED_W(boot->sectors));
    printf("Sector/Fat: %d, %04x\n", boot->fat_length, boot->fat_length);
    printf("Sector/Track: %d, %04x\n", boot->secs_track, boot->secs_track);
    printf("Hidden Sectors: %d, %04x\n", boot->hidden, boot->hidden);
    printf("Total Sectors: %d, %04x\n", boot->total_sect, boot->total_sect);
    printf("Reserved Sectors: %d, %04x\n", boot->reserved, boot->reserved);
    printf("Reserved Sectors 2 %d, %04x\n", boot->reserved2, boot->reserved2);
    printf("\n=============================\n");
}

int main(int argc, char *argv[]) {
    // TODO
    if(argc != 2) {
        print_menu();
        printf("Single argument required\n");
        return EXIT_SUCCESS;
    }

    int fd = open(argv[1], O_RDONLY);

    char* buf = malloc(12);
    if(fd == -1) {
        fprintf(stderr, "File to open the file\n");
        return EXIT_SUCCESS;
    }
    
    char command = ' ';
    do {
        print_menu();

        do {
            command = (char) fgetc(stdin);
        } while (isspace(command) || command == '\n');
        switch (command) {
            case 'l':
                printLabel(fd);
                break;
            case 'i':
            case 'f':
            case 'b':
                boot_sector_to_str(fd);
                break;
            case 'q':
            default:
        }
    } while (command != 'q');

    exit(EXIT_SUCCESS);
}
