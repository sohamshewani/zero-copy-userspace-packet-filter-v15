#include "config.h"
#include "ring_buffer_manager.h"

static uint8_t* buffer = NULL;
static size_t buffer_size = 0;
static size_t head = 0;
static size_t tail = 0;
static int flow_control_enabled = ENABLE_FLOW_CONTROL;

void ring_buffer_manager_init(uint8_t* buffer, size_t size) {
    this->buffer = buffer;
    this->buffer_size = size;
    this->head = 0;
    this->tail = 0;
    this->flow_control_enabled = flow_control_enabled;
}

void ring_buffer_manager_push(uint8_t* data, size_t size) {
    if (flow_control_enabled && ring_buffer_manager_full()) {
        // Flow control
        while (ring_buffer_manager_full()) {
            ring_buffer_manager_pop(NULL, NULL);
        }
    }
    size_t new_tail = (this->tail + size) % this->buffer_size;
    memcpy(this->buffer + this->tail, data, size);
    this->tail = new_tail;
}

int ring_buffer_manager_pop(uint8_t* data, size_t* size) {
    if (this->head == this->tail) {
        // Buffer empty
        return 0;
    }
    if (data) {
        *data = this->buffer + this->head;
    }
    if (size) {
        *size = (this->tail - this->head + this->buffer_size) % this->buffer_size;
    }
    this->head = (this->head + *size) % this->buffer_size;
    return 1;
}

void ring_buffer_manager_flush(void) {
    this->head = 0;
    this->tail = 0;
}

int ring_buffer_manager_full(void) {
    return (this->tail + 1) % this->buffer_size == this->head;
}
