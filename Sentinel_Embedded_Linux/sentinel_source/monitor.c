// monitor.c
#include "monitor.h"
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>

int get_system_load(char *buffer, int max_size) {
    // 1. Open the file
    int fd = open("/proc/loadavg", O_RDONLY);
    if (fd == -1) {
        perror("Failed to open /proc/loadavg");
        return 0; 
    }

    // 2. Read the data directly into the buffer provided by the boss
    ssize_t bytes_read = read(fd, buffer, max_size - 1);
    
    if (bytes_read == -1) {
        perror("Failed to read from file");
        close(fd);
        return 0; 
    }

    // 3. Null-terminate the string
    buffer[bytes_read] = '\0'; 

    close(fd);
    return 1; 
}
