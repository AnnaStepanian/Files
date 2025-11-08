#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define FILENAME "sparse.bin"
#define START_DATA "START"
#define END_DATA "END"
#define SKIP_SIZE (1024 * 1024)

int main() {
    int fd;
    ssize_t bytes_written;
    off_t file_size;

    fd = open(FILENAME, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 0) {
        fprintf(stderr, "Error: Failed to open/create file '%s': %s\n", 
                FILENAME, strerror(errno));
        return 1;
    }

    bytes_written = write(fd, START_DATA, strlen(START_DATA));
    if (bytes_written < 0) {
        fprintf(stderr, "Error: Failed to write 'START': %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    if (lseek(fd, SKIP_SIZE, SEEK_CUR) < 0) {
        fprintf(stderr, "Error: Failed to seek forward: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    bytes_written = write(fd, END_DATA, strlen(END_DATA));
    if (bytes_written < 0) {
        fprintf(stderr, "Error: Failed to write 'END': %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    if (close(fd) < 0) {
        fprintf(stderr, "Error: Failed to close file: %s\n", 
                strerror(errno));
        return 1;
    }

    fd = open(FILENAME, O_RDONLY);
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

    printf("Apparent file size: %ld bytes\n", (long)file_size);

    // Sparse files contain "holes" - regions that haven't been written to.
    // When we use lseek to skip forward without writing, the file system
    // doesn't allocate actual disk blocks for those skipped regions. The
    // apparent size (shown by ls -l) includes the holes, but the actual
    // disk usage (shown by du) only counts the allocated blocks. Therefore,
    // du will show a much smaller size (only the space for "START" and "END"
    // plus some metadata) compared to the apparent size (which includes the
    // 1 MiB hole in between).
    printf("Note: Use 'du -h sparse.bin' to see actual disk usage (much smaller)\n");

    if (close(fd) < 0) {
        fprintf(stderr, "Error: Failed to close file: %s\n", 
                strerror(errno));
        return 1;
    }

    return 0;
}

