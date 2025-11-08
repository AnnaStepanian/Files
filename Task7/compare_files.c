#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 4096

int main() {
    char file1_path[256];
    char file2_path[256];
    int fd1, fd2;
    char buffer1[BUFFER_SIZE];
    char buffer2[BUFFER_SIZE];
    ssize_t bytes_read1, bytes_read2;
    size_t total_bytes = 0;
    size_t i;
    int min_read;

    printf("Enter first file path: ");
    if (fgets(file1_path, sizeof(file1_path), stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read first file path\n");
        return 1;
    }
    file1_path[strcspn(file1_path, "\n")] = '\0';

    printf("Enter second file path: ");
    if (fgets(file2_path, sizeof(file2_path), stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read second file path\n");
        return 1;
    }
    file2_path[strcspn(file2_path, "\n")] = '\0';

    fd1 = open(file1_path, O_RDONLY);
    if (fd1 < 0) {
        fprintf(stderr, "Error: Failed to open first file '%s': %s\n", 
                file1_path, strerror(errno));
        return 1;
    }

    fd2 = open(file2_path, O_RDONLY);
    if (fd2 < 0) {
        fprintf(stderr, "Error: Failed to open second file '%s': %s\n", 
                file2_path, strerror(errno));
        close(fd1);
        return 1;
    }

    while (1) {
        bytes_read1 = read(fd1, buffer1, BUFFER_SIZE);
        if (bytes_read1 < 0) {
            fprintf(stderr, "Error: Failed to read from first file: %s\n", 
                    strerror(errno));
            close(fd1);
            close(fd2);
            return 1;
        }

        bytes_read2 = read(fd2, buffer2, BUFFER_SIZE);
        if (bytes_read2 < 0) {
            fprintf(stderr, "Error: Failed to read from second file: %s\n", 
                    strerror(errno));
            close(fd1);
            close(fd2);
            return 1;
        }

        if (bytes_read1 == 0 && bytes_read2 == 0) {
            printf("Files are identical\n");
            close(fd1);
            close(fd2);
            return 0;
        }

        min_read = (bytes_read1 < bytes_read2) ? bytes_read1 : bytes_read2;

        for (i = 0; i < (size_t)min_read; i++) {
            if (buffer1[i] != buffer2[i]) {
                printf("Files differ at byte %zu\n", total_bytes + i);
                close(fd1);
                close(fd2);
                return 1;
            }
        }

        total_bytes += min_read;

        if (bytes_read1 != bytes_read2) {
            printf("Files differ at byte %zu\n", total_bytes);
            close(fd1);
            close(fd2);
            return 1;
        }
    }

    close(fd1);
    close(fd2);
    return 0;
}


