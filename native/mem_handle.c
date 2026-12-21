#include "mem_handle.h"

#include <stddef.h>
#include <string.h>

typedef struct BendMemHandleEntry {
    void* ptr;
    size_t size_bytes;
    uint32_t generation;
    int retired;
} BendMemHandleEntry;

static BendMemHandleEntry handle_table[BEND_MEM_HANDLE_CAPACITY];

static BendMemStatus bend_mem_handle_lookup(BendMemHandle handle, BendMemHandleEntry** out_entry)
{
    uint32_t slot = (uint32_t)handle;
    uint32_t generation = (uint32_t)(handle >> 32);
    if (handle == 0 || slot == 0 || slot > BEND_MEM_HANDLE_CAPACITY || generation == 0)
        return BEND_MEM_ERR_INVALID_ARG;
    BendMemHandleEntry* entry = &handle_table[slot - 1];
    if (entry->ptr == NULL || entry->generation != generation)
        return BEND_MEM_ERR_INVALID_ARG;
    *out_entry = entry;
    return BEND_MEM_OK;
}

BendMemStatus bend_mem_handle_alloc(size_t size_bytes, BendMemHandle* out_handle)
{
    if (out_handle == NULL)
        return BEND_MEM_ERR_INVALID_ARG;
    *out_handle = 0;
    if (size_bytes == 0)
        return BEND_MEM_ERR_INVALID_ARG;
    size_t slot = BEND_MEM_HANDLE_CAPACITY;
    for (size_t i = 0; i < BEND_MEM_HANDLE_CAPACITY; ++i) {
        if (handle_table[i].ptr == NULL && !handle_table[i].retired) {
            slot = i;
            break;
        }
    }
    if (slot == BEND_MEM_HANDLE_CAPACITY)
        return BEND_MEM_ERR_OUT_OF_MEMORY;
    void* ptr = NULL;
    BendMemStatus status = sys_alloc_raw(size_bytes, &ptr);
    if (status != BEND_MEM_OK)
        return status;
    BendMemHandleEntry* entry = &handle_table[slot];
    if (entry->generation == 0)
        entry->generation = 1;
    entry->ptr = ptr;
    entry->size_bytes = size_bytes;
    *out_handle = ((uint64_t)entry->generation << 32) | (uint64_t)(slot + 1);
    return BEND_MEM_OK;
}

BendMemStatus bend_mem_handle_zero(BendMemHandle handle)
{
    BendMemHandleEntry* entry = NULL;
    BendMemStatus status = bend_mem_handle_lookup(handle, &entry);
    if (status != BEND_MEM_OK)
        return status;
    return sys_zero_mem(entry->ptr, entry->size_bytes);
}

BendMemStatus bend_mem_handle_read(BendMemHandle handle, size_t offset, void* out_data, size_t size_bytes)
{
    BendMemHandleEntry* entry = NULL;
    BendMemStatus status = bend_mem_handle_lookup(handle, &entry);
    if (status != BEND_MEM_OK)
        return status;
    if (out_data == NULL || size_bytes == 0 || offset > entry->size_bytes || size_bytes > entry->size_bytes - offset)
        return BEND_MEM_ERR_INVALID_ARG;
    memcpy(out_data, (const unsigned char*)entry->ptr + offset, size_bytes);
    return BEND_MEM_OK;
}

BendMemStatus bend_mem_handle_write(BendMemHandle handle, size_t offset, const void* data, size_t size_bytes)
{
    BendMemHandleEntry* entry = NULL;
    BendMemStatus status = bend_mem_handle_lookup(handle, &entry);
    if (status != BEND_MEM_OK)
        return status;
    if (data == NULL || size_bytes == 0 || offset > entry->size_bytes || size_bytes > entry->size_bytes - offset)
        return BEND_MEM_ERR_INVALID_ARG;
    memcpy((unsigned char*)entry->ptr + offset, data, size_bytes);
    return BEND_MEM_OK;
}

BendMemStatus bend_mem_handle_free(BendMemHandle handle)
{
    BendMemHandleEntry* entry = NULL;
    BendMemStatus status = bend_mem_handle_lookup(handle, &entry);
    if (status != BEND_MEM_OK)
        return status;
    status = sys_free_raw(entry->ptr, entry->size_bytes);
    if (status != BEND_MEM_OK)
        return status;
    entry->ptr = NULL;
    entry->size_bytes = 0;
    if (entry->generation == UINT32_MAX)
        entry->retired = 1;
    else
        entry->generation += 1;
    return BEND_MEM_OK;
}

BendMemStatus bend_mem_handle_view(BendMemHandle handle, void** out_ptr, size_t* out_size_bytes)
{
    BendMemHandleEntry* entry = NULL;
    BendMemStatus status = bend_mem_handle_lookup(handle, &entry);
    if (status != BEND_MEM_OK)
        return status;
    if (out_ptr == NULL || out_size_bytes == NULL)
        return BEND_MEM_ERR_INVALID_ARG;
    *out_ptr = entry->ptr;
    *out_size_bytes = entry->size_bytes;
    return BEND_MEM_OK;
}
