#include <stdio.h>
#include <stdlib.h>
#include "packet_reader.h"
#include "ring_buffer_manager.h"
#include "packet_processor.h"

int main(int argc, char *argv[]) {
	if (argc != 2) {
		printf("Usage: %s <file>
", argv[0]);
		return 1;
	}
	ring_buffer_t *ring_buffer = ring_buffer_init();
	if (ring_buffer == NULL) {
		printf("Failed to initialize ring buffer.
");
		return 1;
	}

	packet_reader_t *reader = packet_reader_init(ring_buffer, argv[1]);
	if (reader == NULL) {
		printf("Failed to initialize packet reader.
");
		return 1;
	}

	packet_processor_t *processor = packet_processor_init(ring_buffer);
	if (processor == NULL) {
		printf("Failed to initialize packet processor.
");
		return 1;
	}

	while (1) {
		if (packet_reader_read(reader) == 0) {
			break;
		}
		packet_processor_process(processor);
	}

	packet_processor_destroy(processor);
	packet_reader_destroy(reader);
	ring_buffer_destroy(ring_buffer);

	return 0;
}