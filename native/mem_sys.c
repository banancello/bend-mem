#ifndef _DEFAULT_SOURCE
#define _DEFAULT_SOURCE
#endif

#include "mem_sys.h"
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <sys/mman.h>
#endif

BendMemStatus sys_alloc_raw(size_t size_bytes, void** out_ptr)
{
    if (out_ptr == NULL)
        return BEND_MEM_ERR_INVALID_ARG;

    *out_ptr = NULL;

    if (size_bytes == 0)
        return BEND_MEM_ERR_INVALID_ARG;

#ifdef _WIN32
    *out_ptr = VirtualAlloc(NULL, size_bytes, MEM_COMMIT | MEM_RESERVE,
                             PAGE_READWRITE);
    return *out_ptr == NULL ? BEND_MEM_ERR_OUT_OF_MEMORY : BEND_MEM_OK;
#else
    void* addr = mmap(NULL, size_bytes, PROT_READ | PROT_WRITE,
                      MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (addr == MAP_FAILED) {
        *out_ptr = NULL;
        return BEND_MEM_ERR_OUT_OF_MEMORY;
    }

    *out_ptr = addr;
    return BEND_MEM_OK;
#endif
}

BendMemStatus sys_free_raw(void* ptr, size_t size_bytes)
{
    if (ptr == NULL || size_bytes == 0)
        return BEND_MEM_ERR_INVALID_ARG;

#ifdef _WIN32
    return VirtualFree(ptr, 0, MEM_RELEASE) ? BEND_MEM_OK
                                             : BEND_MEM_ERR_FREE_FAILED;
#else
    return munmap(ptr, size_bytes) == 0 ? BEND_MEM_OK
                                        : BEND_MEM_ERR_FREE_FAILED;
#endif
}

BendMemStatus sys_zero_mem(void* ptr, size_t size_bytes)
{
    if (ptr == NULL || size_bytes == 0)
        return BEND_MEM_ERR_INVALID_ARG;

    memset(ptr, 0, size_bytes);
    return BEND_MEM_OK;
}
