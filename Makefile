CC=gcc
CFLAGS=-Wall -Wextra -std=c99
SRCS=src/packet_reader.c src/ring_buffer_manager.c src/packet_processor.c src/main.c
OBJS=$(SRCS:.c=.o)
TARGET=zero_copy_filter

all: $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)

test: all
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)
	find tests -name '*~' -exec rm -f {} \;
