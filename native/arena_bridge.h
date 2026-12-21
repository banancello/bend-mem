#ifndef BEND_ARENA_BRIDGE_H
#define BEND_ARENA_BRIDGE_H
#include <stddef.h>
#include <stdint.h>
int bend_arena_io_view(uint32_t arena_handle, uint32_t offset, size_t size, void **out_ptr, uint32_t *out_used, uint32_t *out_capacity);
int bend_arena_io_reserve(uint32_t arena_handle, size_t size, size_t alignment, uint32_t *out_offset, void **out_ptr);
#endif
