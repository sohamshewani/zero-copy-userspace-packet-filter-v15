#ifndef PACKET_READER_H
#define PACKET_READER_H

#include <stdint.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>

// Function prototypes
void packet_reader_init(int socket_fd);
void packet_reader_run(void);
void packet_reader_stop(void);

#endif // PACKET_READER_H