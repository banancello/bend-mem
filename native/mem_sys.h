#ifndef BEND_MEM_SYS_H
#define BEND_MEM_SYS_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum BendMemStatus {
    BEND_MEM_OK = 0,
    BEND_MEM_ERR_INVALID_ARG = 1,
    BEND_MEM_ERR_OUT_OF_MEMORY = 2,
    BEND_MEM_ERR_FREE_FAILED = 3
} BendMemStatus;

BendMemStatus sys_alloc_raw(size_t size_bytes, void** out_ptr);
BendMemStatus sys_free_raw(void* ptr, size_t size_bytes);
BendMemStatus sys_zero_mem(void* ptr, size_t size_bytes);

#ifdef __cplusplus
}
#endif

#endif
