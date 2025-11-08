#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <errno.h>

#define BUFFER_SIZE 4096

int main() {
    char source_path[256];
    char dest_path[256];
    int source_fd, dest_fd;
    char buffer[BUFFER_SIZE];
    ssize_t bytes_read, bytes_written;
    size_t total_bytes = 0;

    printf("Enter source file path: ");
    if (fgets(source_path, sizeof(source_path), stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read source file path\n");
        return 1;
    }
    
    source_path[strcspn(source_path, "\n")] = '\0';

    printf("Enter destination file path: ");
    if (fgets(dest_path, sizeof(dest_path), stdin) == NULL) {
        fprintf(stderr, "Error: Failed to read destination file path\n");
        return 1;
    }
    
    dest_path[strcspn(dest_path, "\n")] = '\0';

    source_fd = open(source_path, O_RDONLY);
    if (source_fd < 0) {
        fprintf(stderr, "Error: Failed to open source file '%s': %s\n", 
                source_path, strerror(errno));
        return 1;
    }

    dest_fd = open(dest_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (dest_fd < 0) {
        fprintf(stderr, "Error: Failed to open/create destination file '%s': %s\n", 
                dest_path, strerror(errno));
        close(source_fd);
        return 1;
    }

    while ((bytes_read = read(source_fd, buffer, BUFFER_SIZE)) > 0) {
        bytes_written = write(dest_fd, buffer, bytes_read);
        if (bytes_written < 0) {
            fprintf(stderr, "Error: Failed to write to destination file: %s\n", 
                    strerror(errno));
            close(source_fd);
            close(dest_fd);
            return 1;
        }
        if (bytes_written != bytes_read) {
            fprintf(stderr, "Error: Partial write detected (read %zd bytes, wrote %zd bytes)\n", 
                    bytes_read, bytes_written);
            close(source_fd);
            close(dest_fd);
            return 1;
        }
        total_bytes += bytes_written;
    }

    if (bytes_read < 0) {
        fprintf(stderr, "Error: Failed to read from source file: %s\n", 
                strerror(errno));
        close(source_fd);
        close(dest_fd);
        return 1;
    }

    if (close(source_fd) < 0) {
        fprintf(stderr, "Error: Failed to close source file: %s\n", 
                strerror(errno));
        close(dest_fd);
        return 1;
    }

    if (close(dest_fd) < 0) {
        fprintf(stderr, "Error: Failed to close destination file: %s\n", 
                strerror(errno));
        return 1;
    }

    printf("Successfully copied %zu bytes from '%s' to '%s'\n", 
           total_bytes, source_path, dest_path);

    return 0;
}

