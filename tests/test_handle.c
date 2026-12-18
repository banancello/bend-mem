#include "../native/mem_handle.c"

#include <assert.h>
#include <stdint.h>
#include <string.h>

int main(void)
{
    BendMemHandle handle = 0;
    assert(bend_mem_handle_alloc(4096, &handle) == BEND_MEM_OK);
    assert(handle != 0);

    uint32_t slot = (uint32_t)handle;
    assert(slot > 0 && slot <= BEND_MEM_HANDLE_CAPACITY);

    unsigned char* memory = handle_table[slot - 1].ptr;
    memset(memory, 0xA5, 4096);
    assert(bend_mem_handle_zero(handle) == BEND_MEM_OK);
    for (size_t i = 0; i < 4096; ++i)
        assert(memory[i] == 0);

    assert(bend_mem_handle_free(handle) == BEND_MEM_OK);
    assert(bend_mem_handle_zero(handle) == BEND_MEM_ERR_INVALID_ARG);
    assert(bend_mem_handle_free(handle) == BEND_MEM_ERR_INVALID_ARG);
    assert(bend_mem_handle_free(UINT64_MAX) == BEND_MEM_ERR_INVALID_ARG);

    BendMemHandle replacement = 0;
    assert(bend_mem_handle_alloc(64, &replacement) == BEND_MEM_OK);
    assert(replacement != handle);
    assert(bend_mem_handle_zero(handle) == BEND_MEM_ERR_INVALID_ARG);
    assert(bend_mem_handle_free(replacement) == BEND_MEM_OK);

    BendMemHandle handles[BEND_MEM_HANDLE_CAPACITY];
    for (size_t i = 0; i < BEND_MEM_HANDLE_CAPACITY; ++i) {
        handles[i] = 0;
        assert(bend_mem_handle_alloc(1, &handles[i]) == BEND_MEM_OK);
        assert(handles[i] != 0);
    }

    BendMemHandle extra = UINT64_MAX;
    assert(bend_mem_handle_alloc(1, &extra) == BEND_MEM_ERR_OUT_OF_MEMORY);
    assert(extra == 0);

    BendMemHandle stale = handles[0];
    assert(bend_mem_handle_free(stale) == BEND_MEM_OK);

    BendMemHandle reused = 0;
    assert(bend_mem_handle_alloc(1, &reused) == BEND_MEM_OK);
    assert(reused != stale);
    assert(bend_mem_handle_zero(stale) == BEND_MEM_ERR_INVALID_ARG);
    assert(bend_mem_handle_free(stale) == BEND_MEM_ERR_INVALID_ARG);

    for (size_t i = 1; i < BEND_MEM_HANDLE_CAPACITY; ++i)
        assert(bend_mem_handle_free(handles[i]) == BEND_MEM_OK);
    assert(bend_mem_handle_free(reused) == BEND_MEM_OK);

    assert(bend_mem_handle_alloc(0, &extra) == BEND_MEM_ERR_INVALID_ARG);
    assert(extra == 0);

    return 0;
}
