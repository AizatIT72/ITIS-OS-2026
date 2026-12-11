#include <stdio.h>
#include <sys/stat.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Specify two file names\n");
        return 1;
    }
    FILE *source = fopen(argv[1], "r");
    if (source == NULL) {
        perror("Opening source error");
        return 1;
    }
    FILE *destination = fopen(argv[2], "w");
    if (destination == NULL) {
        perror("Opening destination error");
        fclose(source);
        return 1;
    }
    int c;
    int error = 0;
    while ((c = getc(source)) != EOF) {
        if (putc(c, destination) == EOF) {
            perror("Writing error");
            error = 1;
            break;
        }
    }
    if (ferror(source)) {
        perror("Reading error");
        error = 1;
    }
    if (fclose(source) == EOF) {
        perror("Closing source error");
        error = 1;
    }
    if (fclose(destination) == EOF) {
        perror("Closing destination error");
        error = 1;
    }
    struct stat info;
    if (stat(argv[1], &info) == -1) {
        perror("Stat error");
        return 1;
    }
    if (chmod(argv[2], info.st_mode & 0777) == -1) {
        perror("Permission copying error");
        return 1;
    }
    return error;
}
