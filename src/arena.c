#include "mem_handle.h"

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

#ifdef CID(Arena.create)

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
    entry->active = 1;

    uint32_t handle = (entry->generation << ARENA_SLOT_BITS) |
                      (uint32_t)(slot + 1);
    return arena_result(e, w, (Term)handle, 0);
}

static void __attribute__((constructor)) arena_create_use(void)
{
    io_eff(CID(Arena.create), arena_create_run);
}

#endif

#ifdef CID(Arena.alloc)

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
    if (size == 0 || alignment == 0) {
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
    return arena_result(e, w, (Term)offset, 0);
}

static void __attribute__((constructor)) arena_alloc_use(void)
{
    io_eff(CID(Arena.alloc), arena_alloc_run);
}

#endif

#ifdef CID(Arena.checkpoint)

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
    io_eff(CID(Arena.checkpoint), arena_checkpoint_run);
}

#endif

#ifdef CID(Arena.restore_raw)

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
    io_eff(CID(Arena.restore_raw), arena_restore_raw_run);
}

#endif

#ifdef CID(Arena.reset)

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
    io_eff(CID(Arena.reset), arena_reset_run);
}

#endif

#ifdef CID(Arena.destroy)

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
    io_eff(CID(Arena.destroy), arena_destroy_run);
}

#endif
