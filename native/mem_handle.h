#ifndef BEND_MEM_HANDLE_H
#define BEND_MEM_HANDLE_H

#include "mem_sys.h"
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef uint64_t BendMemHandle;

#define BEND_MEM_HANDLE_CAPACITY 1024u

BendMemStatus bend_mem_handle_alloc(uint64_t size_bytes, BendMemHandle* out_handle);
BendMemStatus bend_mem_handle_zero(BendMemHandle handle);
BendMemStatus bend_mem_handle_free(BendMemHandle handle);

#ifdef __cplusplus
}
#endif

#endif
