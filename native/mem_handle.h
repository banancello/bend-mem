#ifndef BEND_MEM_HANDLE_H
#define BEND_MEM_HANDLE_H

#include "mem_sys.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t BendMemHandle;

#define BEND_MEM_HANDLE_CAPACITY 1024u

BendMemStatus bend_mem_handle_alloc(size_t size_bytes, BendMemHandle* out_handle);
BendMemStatus bend_mem_handle_view(BendMemHandle handle, void** out_ptr, size_t* out_size_bytes);
BendMemStatus bend_mem_handle_zero(BendMemHandle handle);
BendMemStatus bend_mem_handle_read(BendMemHandle handle, size_t offset, void* out_data, size_t size_bytes);
BendMemStatus bend_mem_handle_write(BendMemHandle handle, size_t offset, const void* data, size_t size_bytes);
BendMemStatus bend_mem_handle_free(BendMemHandle handle);

#ifdef __cplusplus
}
#endif

#endif
