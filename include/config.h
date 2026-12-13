#ifndef CONFIG_H
#define CONFIG_H

// Configuration constants and macros
#define RING_BUFFER_SIZE 4096
#define SLIDING_WINDOW_SIZE 256
#define MAX_PACKET_SIZE 1514

// Flow control constants
#define ENABLE_FLOW_CONTROL 1

// Debug flags
#define DEBUG_PACKET_READER 0
#define DEBUG_RING_BUFFER_MANAGER 0
#define DEBUG_PACKET_PROCESSOR 0

#endif // CONFIG_H