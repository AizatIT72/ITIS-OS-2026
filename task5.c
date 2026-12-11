#include <stdio.h>
#include <dirent.h>
#include <errno.h>

int showDirectory(const char *path) {
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror("Opening directory error");
        return 1;
    }
    struct dirent *entry;
    int error = 0;
    printf("\nDirectory: %s\n", path);
    errno = 0;
    while ((entry = readdir(dir)) != NULL) {
        printf("%s\n", entry->d_name);
        errno = 0;
    }
    if (errno != 0) {
        perror("Reading directory error");
        error = 1;
    }
    if (closedir(dir) == -1) {
        perror("Closing directory error");
        error = 1;
    }
    return error;
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Specify a directory\n");
        return 1;
    }
    int error1 = showDirectory(".");
    int error2 = showDirectory(argv[1]);
    return error1 || error2;
}
