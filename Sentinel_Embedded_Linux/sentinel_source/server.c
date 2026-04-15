// server.c
#include <stdio.h>
#include <unistd.h>
#include <string.h>
#include <sys/socket.h>
#include <netinet/in.h>


#include "logger.h"
#include "monitor.h"

int main() {
    int server_fd, client_fd;
    struct sockaddr_in address;
    int port = 8080;

    // 1. Setup the Socket 
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(port);
    
    bind(server_fd, (struct sockaddr *)&address, sizeof(address));
    listen(server_fd, 3);

    printf("Sentinel Daemon running on port %d...\n", port);

    // 2. The Infinite Loop 
    while (1) {
        int addrlen = sizeof(address);
        
        // PAUSE:
        client_fd = accept(server_fd, (struct sockaddr *)&address, (socklen_t*)&addrlen);
        
        // BOSS COMMAND 1: Tell the Logger to record the connection
        log_message("New client connected!\n");

        // BOSS COMMAND 2: Tell the Monitor to get the system load
        char my_bucket[1024]; // Create an empty bucket
        int success = get_system_load(my_bucket, sizeof(my_bucket));

        if (success == 1) {
            // BOSS COMMAND 3: Send the data to the web browser!
            
            // First, send the HTTP handshake so the browser accepts the data
            char *http_header = "HTTP/1.1 200 OK\nContent-Type: text/plain\n\nSystem Load Average:\n";
            write(client_fd, http_header, strlen(http_header));

            // Next, send the actual bucket of data the Monitor collected
            write(client_fd, my_bucket, strlen(my_bucket));
            
            log_message("Successfully sent data to client.\n");
        } else {
            // If the monitor failed, send an error to the browser
            char *error_msg = "HTTP/1.1 500 ERROR\n\nFailed to read system load.\n";
            write(client_fd, error_msg, strlen(error_msg));
            
            log_message("Failed to read system data.\n");
        }

        // Hang up the phone so the next person can call
        close(client_fd);
    }

    close(server_fd);
    return 0;
}
