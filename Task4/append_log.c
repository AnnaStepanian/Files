#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>

#define FILENAME "log.txt"
#define BUFFER_SIZE 256
#define PID_PREFIX_LEN 32

int main() {
    int fd;
    char buffer[BUFFER_SIZE];
    char log_entry[BUFFER_SIZE + PID_PREFIX_LEN];
    ssize_t bytes_read;
    off_t file_offset;
    pid_t pid;
    int i, has_newline = 0;

    fd = open(FILENAME, O_WRONLY | O_CREAT | O_APPEND, 0644);
    if (fd < 0) {
        fprintf(stderr, "Error: Failed to open/create file '%s': %s\n", 
                FILENAME, strerror(errno));
        return 1;
    }

    bytes_read = read(0, buffer, BUFFER_SIZE - 1);
    if (bytes_read < 0) {
        fprintf(stderr, "Error: Failed to read from stdin: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    if (bytes_read == 0) {
        close(fd);
        return 0;
    }

    buffer[bytes_read] = '\0';

    for (i = 0; i < bytes_read; i++) {
        if (buffer[i] == '\n') {
            has_newline = 1;
            break;
        }
    }

    pid = getpid();
    snprintf(log_entry, sizeof(log_entry), "PID=%d: %s", pid, buffer);
    
    if (!has_newline) {
        strcat(log_entry, "\n");
    }

    if (write(fd, log_entry, strlen(log_entry)) < 0) {
        fprintf(stderr, "Error: Failed to write to file: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    // Even though O_APPEND forces all writes to go to the end of the file,
    // lseek with SEEK_CUR still returns the current file position. After a write
    // operation with O_APPEND, the file position is automatically updated to
    // point to the end of the file (after the data just written). Therefore,
    // SEEK_CUR will return the offset where the next write would occur, which
    // is the end of the file, giving us a growing offset that reflects the
    // cumulative size of all appended data.
    file_offset = lseek(fd, 0, SEEK_CUR);
    if (file_offset < 0) {
        fprintf(stderr, "Error: Failed to get file offset: %s\n", 
                strerror(errno));
        close(fd);
        return 1;
    }

    printf("File offset after write: %ld\n", (long)file_offset);

    if (close(fd) < 0) {
        fprintf(stderr, "Error: Failed to close file: %s\n", 
                strerror(errno));
        return 1;
    }

    return 0;
}

