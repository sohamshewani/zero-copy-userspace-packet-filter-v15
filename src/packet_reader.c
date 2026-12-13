#include "config.h"
#include "packet_reader.h"
#include <stdio.h>
#include <stdlib.h>

static int socket_fd = -1;

void packet_reader_init(int socket_fd) {
    if (socket_fd < 0) {
        perror("Invalid socket file descriptor");
        exit(EXIT_FAILURE);
    }
    this->socket_fd = socket_fd;
    if (fcntl(socket_fd, F_SETFL, O_NONBLOCK) == -1) {
        perror("Failed to set non-blocking mode");
        exit(EXIT_FAILURE);
    }
}

void packet_reader_run(void) {
    while (1) {
        int bytes_received = recv(socket_fd, packet_reader_buffer, MAX_PACKET_SIZE, 0);
        if (bytes_received <= 0) {
            if (bytes_received == 0) {
                // Connection closed
                printf("Connection closed by peer\n");
                break;
            } else {
                perror("Error receiving data");
                break;
            }
        }
        if (DEBUG_PACKET_READER) {
            printf("Received %d bytes\n", bytes_received);
        }
        ring_buffer_manager_push(packet_reader_buffer, bytes_received);
    }
}

void packet_reader_stop(void) {
    close(socket_fd);
}
