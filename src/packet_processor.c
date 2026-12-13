#include "config.h"
#include "packet_processor.h"

int packet_processor_filter(uint8_t* data, size_t size) {
    // Example filter logic: Drop packets with specific IP addresses
    if (data[12] == 0x01 && data[13] == 0x01) { // Source IP 192.168.1.1
        if (data[16] == 0x01 && data[17] == 0x01) { // Destination IP 192.168.1.1
            printf("Filtered packet with IP 192.168.1.1\n");
            return 0;
        }
    }
    return 1;
}
