#include "mem_handle.h"

#include <errno.h>
#include <stdint.h>
#include <stdlib.h>

#ifndef CID
#pragma clang diagnostic ignored "-Wextra-tokens"
typedef uintptr_t Term;
typedef void* Env;
typedef struct IoWork {
    int code;
    const char* text;
} IoWork;
#define CID(name) 0
extern Term io_res(Env e, IoWork* w, Term value);
extern Term term_pak(uint32_t cid, uint32_t value);
extern void io_eff(uint32_t cid, Term (*run)(Env, Term*, IoWork*));
#endif

#define ECS_SLOT_BITS 11u
#define ECS_SLOT_MASK ((1u << ECS_SLOT_BITS) - 1u)
#define ECS_GENERATION_MAX (UINT32_MAX >> ECS_SLOT_BITS)
#define ECS_ENTITY_CAPACITY (ECS_SLOT_MASK + 1u)
#define ECS_MAX_WORLDS 16u

/* Handles use 11 low zero-based slot bits and 21 high generation bits. */
/* A nonzero generation keeps handle zero invalid while all 2048 slots remain addressable. */
/* Retired pending entities are flushed; max-generation slots become permanent tombstones. */
/* The world table is capped at 16 entries to bound static storage. */

typedef struct EcsEntitySlot {
    uint32_t generation;
    uint64_t component_mask;
    uint8_t active;
    uint8_t retired;
} EcsEntitySlot;

typedef struct EcsWorld {
    EcsEntitySlot* entities;
    uint32_t generation;
    uint8_t active;
    uint8_t retired;
} EcsWorld;

static EcsWorld ecs_worlds[ECS_MAX_WORLDS];

static Term ecs_result(Env e, IoWork* w, Term value, int code)
{
    w->code = code;
    w->text = NULL;
    return io_res(e, w, value);
}

static uint32_t ecs_pack_handle(uint32_t slot, uint32_t generation)
{
    return (generation << ECS_SLOT_BITS) | slot;
}

static int ecs_decode_handle(uint32_t handle, uint32_t* slot, uint32_t* generation)
{
    uint32_t slot_code = handle & ECS_SLOT_MASK;
    uint32_t gen = handle >> ECS_SLOT_BITS;
    if (handle == 0 || gen == 0 || gen > ECS_GENERATION_MAX)
        return EINVAL;
    *slot = slot_code;
    *generation = gen;
    return 0;
}

static int ecs_lookup_world(uint32_t handle, EcsWorld** out_world)
{
    uint32_t slot = 0;
    uint32_t generation = 0;
    if (ecs_decode_handle(handle, &slot, &generation) != 0 ||
        slot >= ECS_MAX_WORLDS)
        return EINVAL;
    EcsWorld* world = &ecs_worlds[slot];
    if (!world->active || world->retired || world->generation != generation)
        return EINVAL;
    *out_world = world;
    return 0;
}

static int ecs_lookup_entity(EcsWorld* world, uint32_t handle,
                             EcsEntitySlot** out_entity, uint32_t* out_slot)
{
    uint32_t slot = 0;
    uint32_t generation = 0;
    if (ecs_decode_handle(handle, &slot, &generation) != 0 ||
        slot >= ECS_ENTITY_CAPACITY)
        return EINVAL;
    EcsEntitySlot* entity = &world->entities[slot];
    if (entity->generation != generation)
        return EINVAL;
    *out_entity = entity;
    if (out_slot != NULL)
        *out_slot = slot;
    return 0;
}

#ifdef CID(Ecs.create_world)
Term ecs_create_world_run(Env e, Term* f, IoWork* w)
{
    (void)f;
    for (uint32_t i = 0; i < ECS_MAX_WORLDS; ++i) {
        EcsWorld* world = &ecs_worlds[i];
        if (!world->active && !world->retired) {
            EcsEntitySlot* entities = calloc(ECS_ENTITY_CAPACITY, sizeof(*entities));
            if (entities == NULL)
                return ecs_result(e, w, 0, ENOMEM);
            if (world->generation == 0)
                world->generation = 1;
            world->entities = entities;
            world->active = 1;
            return ecs_result(e, w, (Term)ecs_pack_handle(i, world->generation), 0);
        }
    }
    return ecs_result(e, w, 0, ENOSPC);
}
static void __attribute__((constructor)) ecs_create_world_use(void)
{
    io_eff(CID(Ecs.create_world), ecs_create_world_run);
}
#endif

#ifdef CID(Ecs.flush_world)
Term ecs_flush_world_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code != 0)
        return ecs_result(e, w, 0, code);
    for (uint32_t i = 0; i < ECS_ENTITY_CAPACITY; ++i) {
        EcsEntitySlot* entity = &world->entities[i];
        if (entity->active && entity->retired) {
            entity->active = 0;
            entity->component_mask = 0;
            if (entity->generation == ECS_GENERATION_MAX) {
                entity->retired = 1;
            } else {
                entity->retired = 0;
                entity->generation += 1;
            }
        }
    }
    return ecs_result(e, w, term_pak(CID(Unit), 0), 0);
}
static void __attribute__((constructor)) ecs_flush_world_use(void)
{
    io_eff(CID(Ecs.flush_world), ecs_flush_world_run);
}
#endif

#ifdef CID(Ecs.destroy_world)
Term ecs_destroy_world_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code != 0)
        return ecs_result(e, w, 0, code);
    free(world->entities);
    world->entities = NULL;
    world->active = 0;
    if (world->generation == ECS_GENERATION_MAX) {
        world->retired = 1;
    } else {
        world->generation += 1;
    }
    return ecs_result(e, w, term_pak(CID(Unit), 0), 0);
}
static void __attribute__((constructor)) ecs_destroy_world_use(void)
{
    io_eff(CID(Ecs.destroy_world), ecs_destroy_world_run);
}
#endif

#ifdef CID(Ecs.spawn)
Term ecs_spawn_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code != 0)
        return ecs_result(e, w, 0, code);
    for (uint32_t i = 0; i < ECS_ENTITY_CAPACITY; ++i) {
        EcsEntitySlot* entity = &world->entities[i];
        if (!entity->active && !entity->retired) {
            entity->active = 1;
            entity->retired = 0;
            entity->component_mask = 0;
            if (entity->generation == 0)
                entity->generation = 1;
            return ecs_result(e, w, (Term)ecs_pack_handle(i, entity->generation), 0);
        }
    }
    return ecs_result(e, w, 0, ENOSPC);
}
static void __attribute__((constructor)) ecs_spawn_use(void)
{
    io_eff(CID(Ecs.spawn), ecs_spawn_run);
}
#endif

#ifdef CID(Ecs.despawn)
Term ecs_despawn_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    EcsEntitySlot* entity = NULL;
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code == 0)
        code = ecs_lookup_entity(world, (uint32_t)f[1], &entity, NULL);
    if (code != 0 || !entity->active || entity->retired)
        return ecs_result(e, w, 0, EINVAL);
    entity->retired = 1;
    return ecs_result(e, w, term_pak(CID(Unit), 0), 0);
}
static void __attribute__((constructor)) ecs_despawn_use(void)
{
    io_eff(CID(Ecs.despawn), ecs_despawn_run);
}
#endif

#ifdef CID(Ecs.is_alive)
Term ecs_is_alive_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    EcsEntitySlot* entity = NULL;
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code == 0)
        code = ecs_lookup_entity(world, (uint32_t)f[1], &entity, NULL);
    if (code != 0)
        return ecs_result(e, w, 0, EINVAL);
    return ecs_result(e, w, (Term)(entity->active && !entity->retired), 0);
}
static void __attribute__((constructor)) ecs_is_alive_use(void)
{
    io_eff(CID(Ecs.is_alive), ecs_is_alive_run);
}
#endif

#ifdef CID(Ecs.slot)
Term ecs_slot_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    EcsEntitySlot* entity = NULL;
    uint32_t index = 0;
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code == 0)
        code = ecs_lookup_entity(world, (uint32_t)f[1], &entity, &index);
    if (code != 0 || !entity->active || entity->retired)
        return ecs_result(e, w, 0, EINVAL);
    return ecs_result(e, w, (Term)index, 0);
}
static void __attribute__((constructor)) ecs_slot_use(void)
{
    io_eff(CID(Ecs.slot), ecs_slot_run);
}
#endif

#ifdef CID(Ecs.attach)
Term ecs_attach_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    EcsEntitySlot* entity = NULL;
    uint32_t index = 0;
    uint32_t comp_id = (uint32_t)f[2];
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code == 0)
        code = ecs_lookup_entity(world, (uint32_t)f[1], &entity, &index);
    if (code != 0 || !entity->active || entity->retired || comp_id >= 64)
        return ecs_result(e, w, 0, EINVAL);
    entity->component_mask |= UINT64_C(1) << comp_id;
    return ecs_result(e, w, (Term)index, 0);
}
static void __attribute__((constructor)) ecs_attach_use(void)
{
    io_eff(CID(Ecs.attach), ecs_attach_run);
}
#endif

#ifdef CID(Ecs.detach)
Term ecs_detach_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    EcsEntitySlot* entity = NULL;
    uint32_t comp_id = (uint32_t)f[2];
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code == 0)
        code = ecs_lookup_entity(world, (uint32_t)f[1], &entity, NULL);
    if (code != 0 || !entity->active || entity->retired || comp_id >= 64)
        return ecs_result(e, w, 0, EINVAL);
    entity->component_mask &= ~(UINT64_C(1) << comp_id);
    return ecs_result(e, w, term_pak(CID(Unit), 0), 0);
}
static void __attribute__((constructor)) ecs_detach_use(void)
{
    io_eff(CID(Ecs.detach), ecs_detach_run);
}
#endif

#ifdef CID(Ecs.has)
Term ecs_has_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    EcsEntitySlot* entity = NULL;
    uint32_t comp_id = (uint32_t)f[2];
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code == 0)
        code = ecs_lookup_entity(world, (uint32_t)f[1], &entity, NULL);
    if (code != 0 || !entity->active || entity->retired || comp_id >= 64)
        return ecs_result(e, w, 0, EINVAL);
    return ecs_result(e, w, (Term)((entity->component_mask >> comp_id) & 1u), 0);
}
static void __attribute__((constructor)) ecs_has_use(void)
{
    io_eff(CID(Ecs.has), ecs_has_run);
}
#endif

#ifdef CID(Ecs.query_next)
Term ecs_query_next_run(Env e, Term* f, IoWork* w)
{
    EcsWorld* world = NULL;
    int code = ecs_lookup_world((uint32_t)f[0], &world);
    if (code != 0)
        return ecs_result(e, w, 0, code);
    uint32_t start_slot = (uint32_t)f[1];
    if (start_slot >= ECS_ENTITY_CAPACITY)
        return ecs_result(e, w, (Term)UINT32_MAX, 0);
    uint64_t required = ((uint64_t)(uint32_t)f[3] << 32) | (uint32_t)f[2];
    uint64_t excluded = ((uint64_t)(uint32_t)f[5] << 32) | (uint32_t)f[4];
    for (uint32_t i = start_slot; i < ECS_ENTITY_CAPACITY; ++i) {
        EcsEntitySlot* entity = &world->entities[i];
        if (entity->active && !entity->retired &&
            (entity->component_mask & required) == required &&
            (entity->component_mask & excluded) == 0)
            return ecs_result(e, w, (Term)i, 0);
    }
    return ecs_result(e, w, (Term)UINT32_MAX, 0);
}
static void __attribute__((constructor)) ecs_query_next_use(void)
{
    io_eff(CID(Ecs.query_next), ecs_query_next_run);
}
#endif
