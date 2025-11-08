#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

int main() {
    char file_path[256];
    int fd;
    off_t file_size;
    char byte;
    ssize_t bytes_read;

    printf("Enter file path: ");
    if (fgets(file_path, sizeof(file_path), stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read file path\n");
        return 1;
    }

    file_path[strcspn(file_path, "\n")] = '\0';

    fd = open(file_path, O_RDONLY);
    if (fd < 0) {
        fprintf(stderr, "Error: Failed to open file '%s': %s\n", 
                file_path, strerror(errno));
        return 1;
    }

    file_size = lseek(fd, 0, SEEK_END);
    if (file_size < 0) {
        fprintf(stderr, "Error: Failed to determine file size: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    if (file_size == 0) {
        printf("\n");
        close(fd);
        return 0;
    }

    for (off_t i = file_size - 1; i >= 0; i--) {
        if (lseek(fd, i, SEEK_SET) < 0) {
            fprintf(stderr, "Error: Failed to seek to position %ld: %s\n", 
                    (long)i, strerror(errno));
            close(fd);
            return 1;
        }

        bytes_read = read(fd, &byte, 1);
        if (bytes_read < 0) {
            fprintf(stderr, "Error: Failed to read byte at position %ld: %s\n", 
                    (long)i, strerror(errno));
            close(fd);
            return 1;
        }

        if (bytes_read == 1) {
            if (write(STDOUT_FILENO, &byte, 1) < 0) {
                fprintf(stderr, "Error: Failed to write to stdout: %s\n", 
                        strerror(errno));
                close(fd);
                return 1;
            }
        }
    }

    printf("\n");

    if (close(fd) < 0) {
        fprintf(stderr, "Error: Failed to close file: %s\n", 
                strerror(errno));
        return 1;
    }

    return 0;
}


