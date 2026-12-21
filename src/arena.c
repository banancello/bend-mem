#include "mem_handle.h"
#include "arena_bridge.h"

#ifndef io_res
#pragma clang diagnostic ignored "-Wextra-tokens"
typedef uintptr_t Term;
typedef void* Env;
typedef struct IoWork { int code; const char* text; } IoWork;
extern Term io_res(Env e, IoWork* w, Term value);
extern Term term_pak(uint32_t cid, uint32_t value);
extern void io_eff(uint32_t cid, Term (*run)(Env, Term*, IoWork*));
#endif
#ifndef CID
#define C_ID(x) 0
#define CID C_ID
#endif
#include <errno.h>
#include <stdint.h>
#include <stddef.h>

#define ARENA_SLOT_BITS 10u
#define ARENA_SLOT_MASK ((1u << ARENA_SLOT_BITS) - 1u)
#define ARENA_GENERATION_MAX (UINT32_MAX >> ARENA_SLOT_BITS)

typedef struct ArenaEntry {
    BendMemHandle memory;
    uint32_t capacity;
    uint32_t used;
    uint32_t peak_used;
    uint32_t generation;
    int active;
    int retired;
} ArenaEntry;

static ArenaEntry arena_table[BEND_MEM_HANDLE_CAPACITY];

static int arena_status_errno(BendMemStatus status)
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

static Term arena_result(Env e, IoWork* w, Term value, int code)
{
    w->code = code;
    w->text = NULL;
    return io_res(e, w, value);
}

static int arena_lookup(uint32_t handle, ArenaEntry** out_entry)
{
    uint32_t slot_code = handle & ARENA_SLOT_MASK;
    uint32_t generation = handle >> ARENA_SLOT_BITS;

    if (slot_code == 0 || slot_code > BEND_MEM_HANDLE_CAPACITY ||
        generation == 0) {
        return EINVAL;
    }

    ArenaEntry* entry = &arena_table[slot_code - 1];
    if (!entry->active || entry->generation != generation) {
        return EINVAL;
    }

    *out_entry = entry;
    return 0;
}

#ifdef CID(create)
Term arena_create_run(Env e, Term* f, IoWork* w)
{
    uint32_t capacity = (uint32_t)f[0];
    if (capacity == 0) {
        return arena_result(e, w, 0, EINVAL);
    }

    size_t slot = BEND_MEM_HANDLE_CAPACITY;
    for (size_t i = 0; i < BEND_MEM_HANDLE_CAPACITY; ++i) {
        if (!arena_table[i].active && !arena_table[i].retired) {
            slot = i;
            break;
        }
    }

    if (slot == BEND_MEM_HANDLE_CAPACITY) {
        return arena_result(e, w, 0, ENOMEM);
    }

    BendMemHandle memory = 0;
    BendMemStatus status = bend_mem_handle_alloc((size_t)capacity, &memory);
    if (status != BEND_MEM_OK) {
        return arena_result(e, w, 0, arena_status_errno(status));
    }

    ArenaEntry* entry = &arena_table[slot];
    if (entry->generation == 0) {
        entry->generation = 1;
    }

    entry->memory = memory;
    entry->capacity = capacity;
    entry->used = 0;
    entry->peak_used = 0;
    entry->active = 1;

    uint32_t handle = (entry->generation << ARENA_SLOT_BITS) |
                      (uint32_t)(slot + 1);
    return arena_result(e, w, (Term)handle, 0);
}

static void __attribute__((constructor)) arena_create_use(void)
{
    io_eff(CID(create), arena_create_run);
}

#endif


#ifdef CID(alloc)
Term arena_alloc_run(Env e, Term* f, IoWork* w)
{
    uint32_t handle = (uint32_t)f[0];
    uint32_t size = (uint32_t)f[1];
    uint32_t alignment = (uint32_t)f[2];
    ArenaEntry* entry = NULL;
    int code = arena_lookup(handle, &entry);

    if (code != 0) {
        return arena_result(e, w, 0, code);
    }
    if (size == 0 || alignment == 0 ||
        (alignment & (alignment - 1u)) != 0) {
        return arena_result(e, w, 0, EINVAL);
    }

    uint32_t remainder = entry->used % alignment;
    uint32_t padding = remainder == 0 ? 0 : alignment - remainder;
    if (padding > UINT32_MAX - entry->used) {
        return arena_result(e, w, 0, EOVERFLOW);
    }

    uint32_t offset = entry->used + padding;
    if (offset > entry->capacity || size > entry->capacity - offset) {
        return arena_result(e, w, 0, ENOMEM);
    }

    entry->used = offset + size;
    if (entry->used > entry->peak_used) entry->peak_used = entry->used;
    return arena_result(e, w, (Term)offset, 0);
}

static void __attribute__((constructor)) arena_alloc_use(void)
{
    io_eff(CID(alloc), arena_alloc_run);
}

#endif


#ifdef CID(checkpoint)
Term arena_checkpoint_run(Env e, Term* f, IoWork* w)
{
    uint32_t handle = (uint32_t)f[0];
    ArenaEntry* entry = NULL;
    int code = arena_lookup(handle, &entry);

    if (code != 0) {
        return arena_result(e, w, 0, code);
    }

    Term checkpoint = io_node(e, CID(Checkpoint), (Term)handle,
                              (Term)entry->used);
    return arena_result(e, w, checkpoint, 0);
}

static void __attribute__((constructor)) arena_checkpoint_use(void)
{
    io_eff(CID(checkpoint), arena_checkpoint_run);
}

#endif


#ifdef CID(restore_raw)
Term arena_restore_raw_run(Env e, Term* f, IoWork* w)
{
    uint32_t handle = (uint32_t)f[0];
    uint32_t checkpoint_arena = (uint32_t)f[1];
    uint32_t checkpoint_offset = (uint32_t)f[2];
    ArenaEntry* entry = NULL;
    int code = arena_lookup(handle, &entry);

    if (code != 0) {
        return arena_result(e, w, 0, code);
    }
    if (checkpoint_arena != handle || checkpoint_offset > entry->used ||
        checkpoint_offset > entry->capacity) {
        return arena_result(e, w, 0, EINVAL);
    }

    entry->used = checkpoint_offset;
    return arena_result(e, w, term_pak(CID(Unit), 0), 0);
}

static void __attribute__((constructor)) arena_restore_raw_use(void)
{
    io_eff(CID(restore_raw), arena_restore_raw_run);
}

#endif


#ifdef CID(reset)
Term arena_reset_run(Env e, Term* f, IoWork* w)
{
    uint32_t handle = (uint32_t)f[0];
    ArenaEntry* entry = NULL;
    int code = arena_lookup(handle, &entry);

    if (code != 0) {
        return arena_result(e, w, 0, code);
    }

    entry->used = 0;
    return arena_result(e, w, term_pak(CID(Unit), 0), 0);
}

static void __attribute__((constructor)) arena_reset_use(void)
{
    io_eff(CID(reset), arena_reset_run);
}

#endif


#ifdef CID(destroy)
Term arena_destroy_run(Env e, Term* f, IoWork* w)
{
    uint32_t handle = (uint32_t)f[0];
    ArenaEntry* entry = NULL;
    int code = arena_lookup(handle, &entry);

    if (code != 0) {
        return arena_result(e, w, 0, code);
    }

    BendMemStatus status = bend_mem_handle_free(entry->memory);
    if (status != BEND_MEM_OK) {
        return arena_result(e, w, 0, arena_status_errno(status));
    }

    entry->memory = 0;
    entry->capacity = 0;
    entry->used = 0;
    entry->active = 0;

    if (entry->generation == ARENA_GENERATION_MAX) {
        entry->retired = 1;
    } else {
        entry->generation += 1;
    }

    return arena_result(e, w, term_pak(CID(Unit), 0), 0);
}

static void __attribute__((constructor)) arena_destroy_use(void)
{
    io_eff(CID(destroy), arena_destroy_run);
}

#endif


int bend_arena_io_view(uint32_t handle, uint32_t offset, size_t size,
                       void **out_ptr, uint32_t *out_used, uint32_t *out_capacity)
{
    ArenaEntry* entry = NULL;
    void* base = NULL;
    size_t bytes = 0;
    if (out_ptr == NULL || out_used == NULL || out_capacity == NULL)
        return EINVAL;
    *out_ptr = NULL;
    if (arena_lookup(handle, &entry) != 0)
        return EINVAL;
    if (bend_mem_handle_view(entry->memory, &base, &bytes) != BEND_MEM_OK ||
        bytes != entry->capacity)
        return EINVAL;
    if (offset > entry->used || size > (size_t)(entry->used - offset) ||
        offset > entry->capacity || size > (size_t)(entry->capacity - offset))
        return EINVAL;
    *out_ptr = (unsigned char*)base + offset;
    *out_used = entry->used;
    *out_capacity = entry->capacity;
    return 0;
}

int bend_arena_io_reserve(uint32_t handle, size_t size, size_t alignment,
                          uint32_t *out_offset, void **out_ptr)
{
    ArenaEntry* entry = NULL;
    void* base = NULL;
    size_t bytes = 0;
    size_t start;
    size_t padding;
    if (out_offset == NULL || out_ptr == NULL || size == 0 ||
        alignment == 0 || (alignment & (alignment - 1u)) != 0)
        return EINVAL;
    *out_ptr = NULL;
    if (arena_lookup(handle, &entry) != 0)
        return EINVAL;
    if (bend_mem_handle_view(entry->memory, &base, &bytes) != BEND_MEM_OK ||
        bytes != entry->capacity)
        return EINVAL;
    start = entry->used;
    padding = (alignment - (start & (alignment - 1u))) & (alignment - 1u);
    if (padding > SIZE_MAX - start || size > SIZE_MAX - start - padding)
        return EOVERFLOW;
    start += padding;
    if (start > entry->capacity || size > (size_t)entry->capacity - start)
        return ENOSPC;
    entry->used = (uint32_t)(start + size);
    if (entry->used > entry->peak_used)
        entry->peak_used = entry->used;
    *out_offset = (uint32_t)start;
    *out_ptr = (unsigned char*)base + start;
    return 0;
}
