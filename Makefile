CC ?= gcc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -O2

.PHONY: all clean

all: build/mem_sys.o

build/mem_sys.o: native/mem_sys.c native/mem_sys.h
	mkdir -p build
	$(CC) $(CFLAGS) -c native/mem_sys.c -o build/mem_sys.o

clean:
	rm -rf build
