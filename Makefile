CC ?= clang
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -O2
BEND ?= bend
BEND_CFLAGS ?= -std=c11 -O2
NATIVE_LIBS ?= -lpthread -lm

.PHONY: all clean test bench

all: build/mem_sys.o build/mem_handle.o

build:
	mkdir -p build

build/mem_sys.o: native/mem_sys.c native/mem_sys.h | build
	$(CC) $(CFLAGS) -c native/mem_sys.c -o $@

build/mem_handle.o: native/mem_handle.c native/mem_handle.h native/mem_sys.h | build
	$(CC) $(CFLAGS) -I native -c native/mem_handle.c -o $@

build/test_handle: tests/test_handle.c build/mem_handle.o build/mem_sys.o
	$(CC) $(CFLAGS) -I native $^ -o $@

build/test_sys: tests/test_sys.c build/mem_sys.o
	$(CC) $(CFLAGS) -I native $^ -o $@

test: all build/test_handle build/test_sys
	test "$(shell $(BEND) version)" = "bend 2.0.41"
	$(BEND) tests/test_math.bend
	$(BEND) PROOF.bend
	./build/test_handle
	./build/test_sys
	@set -e; for name in test_mem test_arena test_pool test_buffer; do \
		$(BEND) tests/$$name.bend -o build/$$name.c; \
		$(CC) $(BEND_CFLAGS) -I native build/$name.c native/mem_handle.c native/mem_sys.c $(NATIVE_LIBS) -o build/$$name; \
		./build/$$name; \
	done

build/particles_bench: examples/particles_bench.bend src/buffer.bend src/buffer.c native/mem_handle.c native/mem_sys.c | build
	$(BEND) examples/particles_bench.bend -o build/particles_bench.c
	$(CC) $(BEND_CFLAGS) -I native build/particles_bench.c native/mem_handle.c native/mem_sys.c $(NATIVE_LIBS) -o $@

bench: build/particles_bench
	./build/particles_bench

clean:
	rm -rf build
