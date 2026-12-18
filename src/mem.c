#include "mem_handle.h"

#include <errno.h>
#include <stdint.h>
#include <stddef.h>

#define MEM_SLOT_BITS 10u
#define MEM_SLOT_MASK ((1u << MEM_SLOT_BITS) - 1u)
#define MEM_GENERATION_MAX (UINT32_MAX >> MEM_SLOT_BITS)

typedef struct MemEntry {
    BendMemHandle memory;
    uint32_t generation;
    int active;
    int retired;
} MemEntry;

static MemEntry mem_table[BEND_MEM_HANDLE_CAPACITY];

static int mem_status_errno(BendMemStatus status)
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

static Term mem_result(Env e, IoWork* w, Term value, int code)
{
    w->code = code;
    w->text = NULL;
    return io_res(e, w, value);
}

static int mem_lookup(uint32_t handle, MemEntry** out_entry)
{
    uint32_t slot_code = handle & MEM_SLOT_MASK;
    uint32_t generation = handle >> MEM_SLOT_BITS;
    if (slot_code == 0 || slot_code > BEND_MEM_HANDLE_CAPACITY ||
        generation == 0) {
        return EINVAL;
    }
    MemEntry* entry = &mem_table[slot_code - 1];
    if (!entry->active || entry->generation != generation) {
        return EINVAL;
    }
    *out_entry = entry;
    return 0;
}

#ifdef CID(alloc)

Term mem_alloc_run(Env e, Term* f, IoWork* w)
{
    uint32_t size = (uint32_t)f[0];
    if (size == 0) {
        return mem_result(e, w, 0, EINVAL);
    }

    size_t slot = BEND_MEM_HANDLE_CAPACITY;
    for (size_t i = 0; i < BEND_MEM_HANDLE_CAPACITY; ++i) {
        if (!mem_table[i].active && !mem_table[i].retired) {
            slot = i;
            break;
        }
    }
    if (slot == BEND_MEM_HANDLE_CAPACITY) {
        return mem_result(e, w, 0, ENOMEM);
    }

    BendMemHandle memory = 0;
    BendMemStatus status = bend_mem_handle_alloc((size_t)size, &memory);
    if (status != BEND_MEM_OK) {
        return mem_result(e, w, 0, mem_status_errno(status));
    }

    MemEntry* entry = &mem_table[slot];
    if (entry->generation == 0) {
        entry->generation = 1;
    }
    entry->memory = memory;
    entry->active = 1;

    uint32_t handle = (entry->generation << MEM_SLOT_BITS) |
                      (uint32_t)(slot + 1);
    return mem_result(e, w, (Term)handle, 0);
}

static void __attribute__((constructor)) mem_alloc_use(void)
{
    io_eff(CID(alloc), mem_alloc_run);
}

#endif

#ifdef CID(zero)

Term mem_zero_run(Env e, Term* f, IoWork* w)
{
    MemEntry* entry = NULL;
    int code = mem_lookup((uint32_t)f[0], &entry);
    if (code != 0) {
        return mem_result(e, w, 0, code);
    }

    BendMemStatus status = bend_mem_handle_zero(entry->memory);
    if (status != BEND_MEM_OK) {
        return mem_result(e, w, 0, mem_status_errno(status));
    }
    return mem_result(e, w, term_pak(CID(Unit), 0), 0);
}

static void __attribute__((constructor)) mem_zero_use(void)
{
    io_eff(CID(zero), mem_zero_run);
}

#endif

#ifdef CID(free)

Term mem_free_run(Env e, Term* f, IoWork* w)
{
    MemEntry* entry = NULL;
    int code = mem_lookup((uint32_t)f[0], &entry);
    if (code != 0) {
        return mem_result(e, w, 0, code);
    }

    BendMemStatus status = bend_mem_handle_free(entry->memory);
    if (status != BEND_MEM_OK) {
        return mem_result(e, w, 0, mem_status_errno(status));
    }

    entry->memory = 0;
    entry->active = 0;
    if (entry->generation == MEM_GENERATION_MAX) {
        entry->retired = 1;
    } else {
        entry->generation += 1;
    }
    return mem_result(e, w, term_pak(CID(Unit), 0), 0);
}

static void __attribute__((constructor)) mem_free_use(void)
{
    io_eff(CID(free), mem_free_run);
}

#endif
