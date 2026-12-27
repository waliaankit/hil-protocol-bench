CC     = gcc
CFLAGS = -std=c11 -Wall -Wextra -Werror -Ibitframe

all: build/frame_demo build/crc_demo build/crc_receiver build/device_loop build/device_resync

build:
	mkdir -p build

build/frame_demo: bitframe/frame_demo.c | build
	$(CC) $(CFLAGS) $< -o $@

build/crc_demo: bitframe/crc_demo.c | build
	$(CC) $(CFLAGS) $< -o $@

build/crc_receiver: device_sim/crc_receiver.c bitframe/bitframe.c | build
	$(CC) $(CFLAGS) $^ -o $@

build/device_loop: device_sim/device_loop.c bitframe/bitframe.c | build
	$(CC) $(CFLAGS) $^ -o $@

build/device_resync: device_sim/device_resync.c bitframe/bitframe.c | build
	$(CC) $(CFLAGS) $^ -o $@

test: all
	python -m pytest -v

clean:
	rm -rf build

.PHONY: all test clean
