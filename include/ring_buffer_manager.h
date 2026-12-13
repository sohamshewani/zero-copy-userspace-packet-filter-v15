#ifndef RING_BUFFER_MANAGER_H
#define RING_BUFFER_MANAGER_H

#include <stdint.h>
#include <stdlib.h>

// Function prototypes
void ring_buffer_manager_init(uint8_t* buffer, size_t size);
void ring_buffer_manager_push(uint8_t* data, size_t size);
int ring_buffer_manager_pop(uint8_t* data, size_t* size);
void ring_buffer_manager_flush(void);

#endif // RING_BUFFER_MANAGER_H