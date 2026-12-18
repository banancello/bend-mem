#include "mem_handle.h"

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

#define POOL_SLOT_BITS 11u
#define POOL_SLOT_MASK ((1u << POOL_SLOT_BITS) - 1u)
#define POOL_GENERATION_MAX (UINT32_MAX >> POOL_SLOT_BITS)

typedef struct PoolEntry {
    BendMemHandle* blocks;
    uint32_t* generations;
    uint32_t* free_stack;
    uint8_t* active;
    uint32_t block_size;
    uint32_t capacity;
    uint32_t free_count;
    uint32_t generation;
    int initialized;
    int retired;
} PoolEntry;

static PoolEntry pool_table[BEND_MEM_HANDLE_CAPACITY];

static int pool_status_errno(BendMemStatus status)
{
    switch (status) {
        case BEND_MEM_OK:
            return 0;
        case BEND_MEM_ERR_INVALID_ARG:
            return EINVAL;
        case BEND_MEM_ERR_OUT_OF_MEMORY:
            return ENOMEM;
        case BEND_MEM_ERR_FREE_FAILED:
            return EIO;
        default:
            return EIO;
    }
}

static Term pool_result(Env e, IoWork* w, Term value, int code)
{
    w->code = code;
    w->text = NULL;
    return io_res(e, w, value);
}

static int pool_lookup(uint32_t handle, PoolEntry** out_entry)
{
    uint32_t slot_code = handle & POOL_SLOT_MASK;
    uint32_t generation = handle >> POOL_SLOT_BITS;

    if (slot_code == 0 || slot_code > BEND_MEM_HANDLE_CAPACITY ||
        generation == 0) {
        return EINVAL;
    }

    PoolEntry* entry = &pool_table[slot_code - 1];
    if (!entry->initialized || entry->generation != generation) {
        return EINVAL;
    }

    *out_entry = entry;
    return 0;
}

static void pool_release_metadata(PoolEntry* entry)
{
    free(entry->blocks);
    free(entry->generations);
    free(entry->free_stack);
    free(entry->active);
    entry->blocks = NULL;
    entry->generations = NULL;
    entry->free_stack = NULL;
    entry->active = NULL;
    entry->block_size = 0;
    entry->capacity = 0;
    entry->free_count = 0;
    entry->initialized = 0;
}

#ifdef CID(create)

Term pool_create_run(Env e, Term* f, IoWork* w)
{
    uint32_t block_size = (uint32_t)f[0];
    uint32_t capacity = (uint32_t)f[1];

    if (block_size == 0 || capacity == 0 || capacity > POOL_SLOT_MASK) {
        return pool_result(e, w, 0, EINVAL);
    }

    size_t slot = BEND_MEM_HANDLE_CAPACITY;
    for (size_t i = 0; i < BEND_MEM_HANDLE_CAPACITY; ++i) {
        if (!pool_table[i].initialized && !pool_table[i].retired) {
            slot = i;
            break;
        }
    }

    if (slot == BEND_MEM_HANDLE_CAPACITY) {
        return pool_result(e, w, 0, ENOMEM);
    }

    PoolEntry* entry = &pool_table[slot];
    BendMemHandle* blocks = calloc(capacity, sizeof(*blocks));
    uint32_t* generations = calloc(capacity, sizeof(*generations));
    uint32_t* free_stack = malloc((size_t)capacity * sizeof(*free_stack));
    uint8_t* active = calloc(capacity, sizeof(*active));

    if (blocks == NULL || generations == NULL ||
        free_stack == NULL || active == NULL) {
        free(blocks);
        free(generations);
        free(free_stack);
        free(active);
        return pool_result(e, w, 0, ENOMEM);
    }

    for (uint32_t i = 0; i < capacity; ++i) {
        BendMemStatus status = bend_mem_handle_alloc(block_size, &blocks[i]);
        if (status != BEND_MEM_OK) {
            for (uint32_t j = 0; j < i; ++j) {
                bend_mem_handle_free(blocks[j]);
            }
            free(blocks);
            free(generations);
            free(free_stack);
            free(active);
            return pool_result(e, w, 0, pool_status_errno(status));
        }
        generations[i] = 1;
        free_stack[i] = capacity - i - 1;
    }

    if (entry->generation == 0) {
        entry->generation = 1;
    }

    entry->blocks = blocks;
    entry->generations = generations;
    entry->free_stack = free_stack;
    entry->active = active;
    entry->block_size = block_size;
    entry->capacity = capacity;
    entry->free_count = capacity;
    entry->initialized = 1;

    uint32_t handle = (entry->generation << POOL_SLOT_BITS) |
                      (uint32_t)(slot + 1);
    return pool_result(e, w, (Term)handle, 0);
}

static void __attribute__((constructor)) pool_create_use(void)
{
    io_eff(CID(create), pool_create_run);
}

#endif

#ifdef CID(alloc)

Term pool_alloc_run(Env e, Term* f, IoWork* w)
{
    uint32_t handle = (uint32_t)f[0];
    PoolEntry* entry = NULL;
    int code = pool_lookup(handle, &entry);

    if (code != 0) {
        return pool_result(e, w, 0, code);
    }
    if (entry->free_count == 0) {
        return pool_result(e, w, 0, ENOMEM);
    }

    uint32_t index = entry->free_stack[--entry->free_count];
    BendMemStatus status = bend_mem_handle_zero(entry->blocks[index]);
    if (status != BEND_MEM_OK) {
        entry->free_stack[entry->free_count++] = index;
        return pool_result(e, w, 0, pool_status_errno(status));
    }

    entry->active[index] = 1;
    uint32_t block = (entry->generations[index] << POOL_SLOT_BITS) |
                     (index + 1);
    return pool_result(e, w, (Term)block, 0);
}

static void __attribute__((constructor)) pool_alloc_use(void)
{
    io_eff(CID(alloc), pool_alloc_run);
}

#endif

#ifdef CID(free)

Term pool_free_run(Env e, Term* f, IoWork* w)
{
    uint32_t handle = (uint32_t)f[0];
    uint32_t block = (uint32_t)f[1];
    PoolEntry* entry = NULL;
    int code = pool_lookup(handle, &entry);

    if (code != 0) {
        return pool_result(e, w, 0, code);
    }

    uint32_t slot_code = block & POOL_SLOT_MASK;
    uint32_t generation = block >> POOL_SLOT_BITS;
    if (slot_code == 0 || slot_code > entry->capacity || generation == 0) {
        return pool_result(e, w, 0, EINVAL);
    }

    uint32_t index = slot_code - 1;
    if (!entry->active[index] || entry->generations[index] != generation) {
        return pool_result(e, w, 0, EINVAL);
    }

    entry->active[index] = 0;
    if (entry->generations[index] == POOL_GENERATION_MAX) {
        entry->generations[index] = 0;
    } else {
        entry->generations[index] += 1;
        entry->free_stack[entry->free_count++] = index;
    }

    return pool_result(e, w, term_pak(CID(Unit), 0), 0);
}

static void __attribute__((constructor)) pool_free_use(void)
{
    io_eff(CID(free), pool_free_run);
}

#endif

#ifdef CID(destroy)

Term pool_destroy_run(Env e, Term* f, IoWork* w)
{
    uint32_t handle = (uint32_t)f[0];
    PoolEntry* entry = NULL;
    int code = pool_lookup(handle, &entry);

    if (code != 0) {
        return pool_result(e, w, 0, code);
    }

    int first_error = 0;
    for (uint32_t i = 0; i < entry->capacity; ++i) {
        BendMemStatus status = bend_mem_handle_free(entry->blocks[i]);
        if (status != BEND_MEM_OK && first_error == 0) {
            first_error = pool_status_errno(status);
        }
    }

    pool_release_metadata(entry);
    if (entry->generation == POOL_GENERATION_MAX) {
        entry->retired = 1;
    } else {
        entry->generation += 1;
    }

    if (first_error != 0) {
        return pool_result(e, w, 0, first_error);
    }

    return pool_result(e, w, term_pak(CID(Unit), 0), 0);
}

static void __attribute__((constructor)) pool_destroy_use(void)
{
    io_eff(CID(destroy), pool_destroy_run);
}

#endif
