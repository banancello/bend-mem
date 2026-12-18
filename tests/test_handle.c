#include "mem_handle.h"

#include <assert.h>
#include <stdint.h>

int main(void)
{
    BendMemHandle handle = 0;

    assert(bend_mem_handle_alloc(4096, &handle) == BEND_MEM_OK);
    assert(handle != 0);

    assert(bend_mem_handle_zero(handle) == BEND_MEM_OK);
    assert(bend_mem_handle_free(handle) == BEND_MEM_OK);

    assert(bend_mem_handle_zero(handle) == BEND_MEM_ERR_INVALID_ARG);
    assert(bend_mem_handle_free(handle) == BEND_MEM_ERR_INVALID_ARG);
    assert(bend_mem_handle_free(UINT64_MAX) == BEND_MEM_ERR_INVALID_ARG);

    return 0;
}
