#ifndef BEND_BUFFER_BRIDGE_H
#define BEND_BUFFER_BRIDGE_H
#include <stddef.h>
#include <stdint.h>
int bend_buffer_view(uint32_t handle, void **ptr, size_t *size, uint32_t *stride);
#endif
