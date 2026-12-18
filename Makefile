CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -O2

.PHONY: all clean test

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

clean:
	rm -rf build
