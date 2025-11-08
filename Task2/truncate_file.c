#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define FILENAME "data.txt"
#define DATA "ABCDEFGHIJKLMNOPQRSTUVWXYZ"
#define DATA_SIZE 26
#define TRUNCATE_SIZE 10

int main() {
    int fd;
    ssize_t bytes_written, bytes_read;
    off_t file_size;
    char buffer[TRUNCATE_SIZE + 1];

    fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "Error: Failed to open/create file '%s': %s\n", 
                FILENAME, strerror(errno));
        return 1;
    }

    bytes_written = write(fd, DATA, DATA_SIZE);
    if (bytes_written < 0) {
        fprintf(stderr, "Error: Failed to write to file: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }
    if (bytes_written != DATA_SIZE) {
        fprintf(stderr, "Error: Partial write (expected %d bytes, wrote %zd)\n", 
                DATA_SIZE, bytes_written);
        close(fd);
        return 1;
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

    file_size = lseek(fd, 0, SEEK_END);
    if (file_size < 0) {
        fprintf(stderr, "Error: Failed to seek to end: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }
    printf("Current file size: %ld bytes\n", (long)file_size);

    if (ftruncate(fd, TRUNCATE_SIZE) < 0) {
        fprintf(stderr, "Error: Failed to truncate file: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    file_size = lseek(fd, 0, SEEK_END);
    if (file_size < 0) {
        fprintf(stderr, "Error: Failed to seek to end after truncate: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }
    printf("New file size after truncate: %ld bytes\n", (long)file_size);

    if (lseek(fd, 0, SEEK_SET) < 0) {
        fprintf(stderr, "Error: Failed to rewind file: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    bytes_read = read(fd, buffer, TRUNCATE_SIZE);
    if (bytes_read < 0) {
        fprintf(stderr, "Error: Failed to read from file: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    buffer[bytes_read] = '\0';

    printf("Remaining content: %s\n", buffer);

    if (close(fd) < 0) {
        fprintf(stderr, "Error: Failed to close file: %s\n", 
                strerror(errno));
        return 1;
    }

    return 0;
}


