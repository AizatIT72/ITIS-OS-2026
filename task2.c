#include <stdio.h>

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Specify a file name\n");
        return 1;
    }
    FILE *file = fopen(argv[1], "w");
    if (file == NULL) {
        perror("Opening error");
        return 1;
    }
    int c;
    int error = 0;
    printf("Enter text: \n");
    while ((c = getc(stdin)) != EOF && c != 6) {
        if (putc(c, file) == EOF) {
            perror("Writing error");
            error = 1;
            break;
        }
    }
    if (ferror(stdin)) {
        perror("Reading error");
        error = 1;
    }
    if (fclose(file) == EOF) {
        perror("Closing error");
        error = 1;
    }
    return error;
}
