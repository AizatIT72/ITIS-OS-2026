#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Specify file name and N\n");
        return 1;
    }
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Opening error");
        return 1;
    }
    int n = atoi(argv[2]);
    int lines = 0;
    int error = 0;
    int c;
    while ((c = getc(file)) != EOF) {
        if (n > 0 && lines == n) {
            printf("\nPress Enter to continue...\n");
            getc(stdin);
            lines = 0;
        }
        if (putc(c, stdout) == EOF) {
            perror("Writing error");
            error = 1;
            break;
        }
        if (c == '\n') {
            lines++;
        }
    }
    if (ferror(file)) {
        perror("Reading error");
        error = 1;
    }
    if (fclose(file) == EOF) {
        perror("Closing error");
        error = 1;
    }
    return error;
}
