#include <stdio.h>
#include <dirent.h>
#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>

int directories = 0;
int files = 0;

void search(char *path, char *name) {
    DIR *dir = opendir(path);

    if (dir == NULL) {
        perror("Opening error");
        return;
    }

    directories++;

    struct dirent *entry;
    struct stat info;
    char fullPath[4096];

    while ((entry = readdir(dir)) != NULL) {
        if (strcmp(entry->d_name, ".") == 0 ||
            strcmp(entry->d_name, "..") == 0)
            continue;

        snprintf(fullPath, sizeof(fullPath),
                 "%s/%s", path, entry->d_name);

        if (entry->d_type == DT_DIR) {
            search(fullPath, name);
        }

        if (entry->d_type == DT_REG) {
            files++;

            if (strcmp(entry->d_name, name) == 0) {
                if (stat(fullPath, &info) == -1) {
                    perror("Stat error");
                    continue;
                }

                printf("Path: %s\n", fullPath);
                printf("Name: %s\n", entry->d_name);
                printf("Size: %ld bytes\n", info.st_size);
                printf("Permissions: %o\n", info.st_mode & 0777);
                printf("Inode: %lu\n", info.st_ino);

                char command[8192];
                snprintf(command, sizeof(command),
                         "stat -c 'Creation date: %%w' \"%s\"", fullPath);
                fflush(stdout);
                system(command);
            }
        }
    }

    closedir(dir);
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Specify directory and file name\n");
        return 1;
    }

    search(argv[1], argv[2]);

    printf("Total directories: %d\n", directories);
    printf("Total files: %d\n", files);

    return 0;
}
