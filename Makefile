CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -O2

.PHONY: all clean test test-bend test-arena test-pool test-buffer

all: build/mem_sys.o build/mem_handle.o

build/mem_sys.o: native/mem_sys.c native/mem_sys.h
	mkdir -p build
	$(CC) $(CFLAGS) -c native/mem_sys.c -o build/mem_sys.o

build/mem_handle.o: native/mem_handle.c native/mem_handle.h native/mem_sys.h
	mkdir -p build
	$(CC) $(CFLAGS) -I native -c native/mem_handle.c -o build/mem_handle.o

test: build/mem_sys.o build/mem_handle.o
	$(CC) $(CFLAGS) -I native tests/test_handle.c build/mem_handle.o build/mem_sys.o -o /tmp/test_handle
	/tmp/test_handle
	rm -f /tmp/test_handle

test-bend:
	bend tests/test_math.bend

test-arena:
	mkdir -p build
	bend tests/test_arena.bend -o build/test_arena.c
	clang -std=c11 -O2 -I native build/test_arena.c native/mem_handle.c native/mem_sys.c -lpthread -lm -o build/test_arena
	./build/test_arena

test-pool:
	mkdir -p build
	bend tests/test_pool.bend -o build/test_pool.c
	clang -std=c11 -O2 -I native build/test_pool.c native/mem_handle.c native/mem_sys.c -lpthread -lm -o build/test_pool
	./build/test_pool

test-buffer:
	mkdir -p build
	bend tests/test_buffer.bend -o build/test_buffer.c
	clang -std=c11 -O2 -I native build/test_buffer.c native/mem_handle.c native/mem_sys.c -lpthread -lm -o build/test_buffer
	./build/test_buffer

clean:
	rm -rf build
