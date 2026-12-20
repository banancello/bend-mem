import Base
import ../src/ecs.bend as Ecs
import ../src/buffer.bend as Buffer
import ../src/arena.bend as Arena

def comp_hp() -> U32:
  0

def comp_pos() -> U32:
  1

def comp_enemy() -> U32:
  2

def handle_not_reused(same: Bool) -> IO(Unit):
  match same:
    case True{}:
      IO.die(Unit, 1, "retired slot reused before flush")
    case False{}:
      IO.print("pending-retired slot remains unavailable before flush")

def check_not_reused_slot(actual: U32, retired: U32) -> IO(Unit):
  handle_not_reused(U32.is_eq(actual, retired))

def show_entity(label: String, entity: U32, slot: U32) -> IO(Unit):
  IO.print(label ++ " handle=" ++ U32.show(entity) ++ " slot=" ++ U32.show(slot))

def update_slot(done: Bool, +hp: U32, +pos: U32, +found: U32) -> IO(Unit):
  match done:
    case True{}:
      IO.print("query: no matching slot")
    case False{}:
      do IO<Unit>:
        old_hp: U32 <- IO.try(U32, Buffer.read_word(hp, found))
        Unit <- IO.try(Unit, Buffer.write_word(hp, found, U32.sub(old_hp, 1)))
        old_x: F32 <- IO.try(F32, Buffer.read_vec3_component(pos, found, 0))
        Unit <- IO.try(Unit, Buffer.write_vec3_component(pos, found, 0, F32.add(old_x, 1.0)))
        IO.print("query slot=" ++ U32.show(found) ++ " HP reduced; position.x advanced")

def show_query_done(done: Bool) -> IO(Unit):
  match done:
    case True{}:
      IO.print("query: complete")
    case False{}:
      IO.print("query: unexpected additional match")

def handle_reused(same: Bool) -> IO(Unit):
  match same:
    case True{}:
      IO.print("generation advanced; freed Goblin slot reused")
    case False{}:
      IO.die(Unit, 1, "replacement did not reuse Goblin slot")

def check_reused_slot(actual: U32, expected: U32) -> IO(Unit):
  handle_reused(U32.is_eq(actual, expected))

def handle_stale(stale: Result<&1, &1, U32 & String, U32>) -> IO(Unit):
  match stale:
    case Fail{error}:
      IO.print("flush complete; old Goblin handle is invalid")
    case Done{value}:
      IO.die(Unit, 1, "old Goblin handle unexpectedly remained valid")

def main() -> IO(Unit):
  do IO<Unit>:
    +world: U32 <- IO.try(U32, Ecs.create_world())
    +hp: U32 <- IO.try(U32, Buffer.create(Buffer.BufferU32{}, 2048))
    +pos: U32 <- IO.try(U32, Buffer.create(Buffer.BufferVec3{}, 2048))
    +events: U32 <- IO.try(U32, Arena.create(4096))
    event_offset: U32 <- IO.try(U32, Arena.alloc(events, 64, 8))
    IO.print("world created; hp and pos buffers=2048; event arena=4096 offset=" ++ U32.show(event_offset))

    +warrior: U32 <- IO.try(U32, Ecs.spawn(world))
    +wizard: U32 <- IO.try(U32, Ecs.spawn(world))
    +goblin: U32 <- IO.try(U32, Ecs.spawn(world))
    +warrior_slot: U32 <- IO.try(U32, Ecs.attach(world, warrior, comp_hp()))
    warrior_pos_slot: U32 <- IO.try(U32, Ecs.attach(world, warrior, comp_pos()))
    +wizard_slot: U32 <- IO.try(U32, Ecs.attach(world, wizard, comp_hp()))
    wizard_pos_slot: U32 <- IO.try(U32, Ecs.attach(world, wizard, comp_pos()))
    +goblin_slot: U32 <- IO.try(U32, Ecs.attach(world, goblin, comp_hp()))
    goblin_pos_slot: U32 <- IO.try(U32, Ecs.attach(world, goblin, comp_pos()))
    goblin_enemy_slot: U32 <- IO.try(U32, Ecs.attach(world, goblin, comp_enemy()))
    Unit <- IO.try(Unit, Buffer.write_word(hp, warrior_slot, 100))
    Unit <- IO.try(Unit, Buffer.write_word(hp, wizard_slot, 70))
    Unit <- IO.try(Unit, Buffer.write_word(hp, goblin_slot, 40))
    Unit <- IO.try(Unit, Buffer.write_vec3_component(pos, warrior_slot, 0, 0.0))
    Unit <- IO.try(Unit, Buffer.write_vec3_component(pos, wizard_slot, 0, 4.0))
    Unit <- IO.try(Unit, Buffer.write_vec3_component(pos, goblin_slot, 0, 8.0))
    Unit <- show_entity("Warrior", warrior, warrior_slot)
    Unit <- show_entity("Wizard", wizard, wizard_slot)
    Unit <- show_entity("Goblin", goblin, goblin_slot)

    IO.print("turn update: query requires HP + POS")
    +first: U32 <- IO.try(U32, Ecs.query_next(world, 0, 3, 0, 0, 0))
    Unit <- update_slot(U32.is_eq(first, 4294967295), hp, pos, first)
    +second: U32 <- IO.try(U32, Ecs.query_next(world, U32.add(first, 1), 3, 0, 0, 0))
    Unit <- update_slot(U32.is_eq(second, 4294967295), hp, pos, second)
    +third: U32 <- IO.try(U32, Ecs.query_next(world, U32.add(second, 1), 3, 0, 0, 0))
    Unit <- update_slot(U32.is_eq(third, 4294967295), hp, pos, third)
    final: U32 <- IO.try(U32, Ecs.query_next(world, U32.add(third, 1), 3, 0, 0, 0))
    Unit <- show_query_done(U32.is_eq(final, 4294967295))
    Unit <- IO.try(Unit, Ecs.despawn(world, goblin))
    pending: U32 <- IO.try(U32, Ecs.is_alive(world, goblin))
    IO.print("Goblin despawned; is_alive before flush=" ++ U32.show(pending))
    +before_flush: U32 <- IO.try(U32, Ecs.spawn(world))
    +before_slot: U32 <- IO.try(U32, Ecs.slot(world, before_flush))
    Unit <- check_not_reused_slot(before_slot, goblin_slot)
    IO.print("spawn before flush uses slot=" ++ U32.show(before_slot) ++ " (Goblin slot=" ++ U32.show(goblin_slot) ++ ")")
    Unit <- IO.try(Unit, Ecs.flush_world(world))
    +replacement: U32 <- IO.try(U32, Ecs.spawn(world))
    +replacement_slot: U32 <- IO.try(U32, Ecs.slot(world, replacement))
    stale: Result<&1, &1, U32 & String, U32> <- Ecs.is_alive(world, goblin)
    Unit <- handle_stale(stale)
    Unit <- check_reused_slot(replacement_slot, goblin_slot)
    IO.print("replacement handle=" ++ U32.show(replacement) ++ " slot=" ++ U32.show(replacement_slot) ++ " (Goblin slot reused)")
    Unit <- IO.try(Unit, Ecs.destroy_world(world))
    Unit <- IO.try(Unit, Buffer.destroy(hp))
    Unit <- IO.try(Unit, Buffer.destroy(pos))
    Unit <- IO.try(Unit, Arena.destroy(events))
    IO.print("resources released; ECS turn example passed")
    IO.pure(Unit, Unit{})
