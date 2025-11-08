#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define FILENAME "numbers.txt"
#define BUFFER_SIZE 1024

int main() {
    int fd;
    char line[16];
    char buffer[BUFFER_SIZE];
    char temp_byte;
    ssize_t bytes_read, bytes_written;
    off_t line4_offset = 0;
    int newline_count = 0;
    int i;
    size_t remainder_size = 0;

    fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "Error: Failed to create file '%s': %s\n", 
                FILENAME, strerror(errno));
        return 1;
    }

    for (i = 1; i <= 10; i++) {
        snprintf(line, sizeof(line), "%d\n", i);
        bytes_written = write(fd, line, strlen(line));
        if (bytes_written < 0) {
            fprintf(stderr, "Error: Failed to write line %d: %s\n", 
                    i, strerror(errno));
            close(fd);
            return 1;
        }
    }

    if (close(fd) < 0) {
        fprintf(stderr, "Error: Failed to close file: %s\n", 
                strerror(errno));
        return 1;
    }

    fd = open(FILENAME, O_RDWR);
    if (fd < 0) {
        fprintf(stderr, "Error: Failed to reopen file '%s': %s\n", 
                FILENAME, strerror(errno));
        return 1;
    }

    if (lseek(fd, 0, SEEK_SET) < 0) {
        fprintf(stderr, "Error: Failed to rewind file: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    while (newline_count < 3) {
        bytes_read = read(fd, &temp_byte, 1);
        if (bytes_read < 0) {
            fprintf(stderr, "Error: Failed to read file: %s\n", 
                    strerror(errno));
            close(fd);
            return 1;
        }
        if (bytes_read == 0) {
            fprintf(stderr, "Error: Unexpected end of file\n");
            close(fd);
            return 1;
        }
        if (temp_byte == '\n') {
            newline_count++;
            if (newline_count == 3) {
                line4_offset = lseek(fd, 0, SEEK_CUR);
                if (line4_offset < 0) {
                    fprintf(stderr, "Error: Failed to get offset: %s\n", 
                            strerror(errno));
                    close(fd);
                    return 1;
                }
                break;
            }
        }
    }

    while ((bytes_read = read(fd, &temp_byte, 1)) > 0 && temp_byte != '\n') {
    }

    while ((bytes_read = read(fd, buffer + remainder_size, 
                              BUFFER_SIZE - remainder_size - 1)) > 0) {
        remainder_size += bytes_read;
        if (remainder_size >= BUFFER_SIZE - 1) {
            break;
        }
    }

    if (bytes_read < 0) {
        fprintf(stderr, "Error: Failed to read remainder: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    buffer[remainder_size] = '\0';

    if (lseek(fd, line4_offset, SEEK_SET) < 0) {
        fprintf(stderr, "Error: Failed to seek to line 4: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    bytes_written = write(fd, "100\n", 4);
    if (bytes_written < 0) {
        fprintf(stderr, "Error: Failed to write '100\\n': %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    if (remainder_size > 0) {
        bytes_written = write(fd, buffer, remainder_size);
        if (bytes_written < 0) {
            fprintf(stderr, "Error: Failed to write remainder: %s\n", 
                    strerror(errno));
            close(fd);
            return 1;
        }
    }

    if (ftruncate(fd, lseek(fd, 0, SEEK_CUR)) < 0) {
        fprintf(stderr, "Error: Failed to truncate file: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    if (lseek(fd, 0, SEEK_SET) < 0) {
        fprintf(stderr, "Error: Failed to rewind for reading: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    printf("Final file content:\n");
    while ((bytes_read = read(fd, buffer, BUFFER_SIZE - 1)) > 0) {
        buffer[bytes_read] = '\0';
        printf("%s", buffer);
    }

    if (bytes_read < 0) {
        fprintf(stderr, "Error: Failed to read final content: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    if (close(fd) < 0) {
        fprintf(stderr, "Error: Failed to close file: %s\n", 
                strerror(errno));
        return 1;
    }

    return 0;
}

