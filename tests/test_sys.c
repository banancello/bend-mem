#include "mem_sys.h"

#include <assert.h>
#include <stddef.h>
#include <stdint.h>

int main(void)
{
    void* ptr = NULL;

    assert(sys_alloc_raw(4096, &ptr) == BEND_MEM_OK);
    assert(ptr != NULL);

    for (size_t i = 0; i < 4096; ++i)
        ((uint8_t*)ptr)[i] = UINT8_C(0xA5);

    assert(sys_zero_mem(ptr, 4096) == BEND_MEM_OK);

    for (size_t i = 0; i < 4096; ++i)
        assert(((uint8_t*)ptr)[i] == 0);

    assert(sys_free_raw(ptr, 4096) == BEND_MEM_OK);

    ptr = (void*)(uintptr_t)1;
    assert(sys_alloc_raw(0, &ptr) == BEND_MEM_ERR_INVALID_ARG);
    assert(ptr == NULL);

    assert(sys_alloc_raw(4096, NULL) == BEND_MEM_ERR_INVALID_ARG);

    return 0;
}
