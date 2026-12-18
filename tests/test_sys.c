#include "mem_sys.h"

#include <assert.h>
#include <string.h>

int main(void)
{
    void* ptr = NULL;

    assert(sys_alloc_raw(4096, &ptr) == BEND_MEM_OK);
    assert(ptr != NULL);

    memset(ptr, 0xA5, 4096);
    assert(sys_zero_mem(ptr, 4096) == BEND_MEM_OK);

    for (size_t i = 0; i < 4096; ++i)
        assert(((unsigned char*)ptr)[i] == 0);

    assert(sys_free_raw(ptr, 4096) == BEND_MEM_OK);

    assert(sys_alloc_raw(0, &ptr) == BEND_MEM_ERR_INVALID_ARG);
    assert(ptr == NULL);

    assert(sys_alloc_raw(4096, NULL) == BEND_MEM_ERR_INVALID_ARG);

    return 0;
}
