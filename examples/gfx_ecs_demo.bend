import Base
import ../src/ecs.bend as Ecs
import ../src/buffer.bend as Buffer
import ../src/arena.bend as Arena
import ../src/io.bend as Io
import ../src/gfx.bend as Gfx

def component_position() -> U32:
  0

def component_velocity() -> U32:
  1

def component_color() -> U32:
  2

@unsafe def finish_seed(done: Bool, +i: U32, count: U32, +world: U32, +positions: U32, +velocities: U32, +colors: U32, +instances: U32) -> IO(Unit):
  match done:
    case True{}:
      IO.pure(Unit, Unit{})
    case False{}:
      do IO<Unit>:
        entity: U32 <- IO.try(U32, Ecs.spawn(world))
        slot_pos: U32 <- IO.try(U32, Ecs.attach(world, entity, component_position()))
        slot_vel: U32 <- IO.try(U32, Ecs.attach(world, entity, component_velocity()))
        slot_color: U32 <- IO.try(U32, Ecs.attach(world, entity, component_color()))
        Unit <- IO.try(Unit, Buffer.write_vec3_component(positions, slot_pos, 0, 0.0))
        Unit <- IO.try(Unit, Buffer.write_vec3_component(positions, slot_pos, 1, 0.0))
        Unit <- IO.try(Unit, Buffer.write_vec3_component(positions, slot_pos, 2, 0.0))
        Unit <- IO.try(Unit, Buffer.write_vec3_component(velocities, slot_vel, 0, 0.0005))
        Unit <- IO.try(Unit, Buffer.write_vec3_component(velocities, slot_vel, 1, 0.0003))
        Unit <- IO.try(Unit, Buffer.write_vec3_component(velocities, slot_vel, 2, 0.0))
        Unit <- IO.try(Unit, Buffer.write_f32(colors, slot_color, 0.65))
        instance_base: U32 = U32.mul(slot_pos, 5)
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, instance_base, 0, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, instance_base, 1, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, instance_base, 2, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, instance_base, 3, 0.65))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 1), 0, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 1), 1, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 1), 2, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 1), 3, 0.65))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 2), 0, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 2), 1, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 2), 2, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 2), 3, 0.65))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 3), 0, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 3), 1, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 3), 2, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 3), 3, 0.65))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 4), 0, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 4), 1, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 4), 2, 0.0))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 4), 3, 0.65))
        finish_seed(U32.is_eq(U32.add(i, 1), count), U32.add(i, 1), count, world, positions, velocities, colors, instances)

@unsafe def update_instances(done: Bool, +cursor: U32, count: U32, +world: U32, +positions: U32, +velocities: U32, +colors: U32, +instances: U32) -> IO(Unit):
  match done:
    case True{}:
      IO.pure(Unit, Unit{})
    case False{}:
      do IO<Unit>:
        slot: U32 <- IO.try(U32, Ecs.query_next(world, cursor, 7, 0, 0, 0))
        px: F32 <- IO.try(F32, Buffer.read_vec3_component(positions, slot, 0))
        py: F32 <- IO.try(F32, Buffer.read_vec3_component(positions, slot, 1))
        pz: F32 <- IO.try(F32, Buffer.read_vec3_component(positions, slot, 2))
        color: F32 <- IO.try(F32, Buffer.read_f32(colors, slot))
        vx: F32 <- IO.try(F32, Buffer.read_vec3_component(velocities, slot, 0))
        vy: F32 <- IO.try(F32, Buffer.read_vec3_component(velocities, slot, 1))
        nx: F32 = F32.add(px, vx)
        ny: F32 = F32.add(py, vy)
        Unit <- IO.try(Unit, Buffer.write_vec3_component(positions, slot, 0, nx))
        Unit <- IO.try(Unit, Buffer.write_vec3_component(positions, slot, 1, ny))
        instance_base: U32 = U32.mul(slot, 5)
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, instance_base, 0, nx))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, instance_base, 1, ny))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, instance_base, 2, pz))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, instance_base, 3, color))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 1), 0, nx))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 1), 1, ny))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 1), 2, pz))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 1), 3, color))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 2), 0, nx))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 2), 1, ny))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 2), 2, pz))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 2), 3, color))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 3), 0, nx))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 3), 1, ny))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 3), 2, pz))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 3), 3, color))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 4), 0, nx))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 4), 1, ny))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 4), 2, pz))
        Unit <- IO.try(Unit, Buffer.write_mat4_component(instances, U32.add(instance_base, 4), 3, color))
        next: U32 = U32.add(slot, 1)
        update_instances(U32.is_eq(next, count), next, count, world, positions, velocities, colors, instances)

def handle_event(is_r: Bool, +world: U32, snapshot: U32) -> IO(Unit):
  match is_r:
    case True{}:
      do IO<Unit>:
        Unit <- IO.try(Unit, Ecs.world_restore(world, snapshot))
        IO.print("ECS snapshot restored")
    case False{}:
      IO.pure(Unit, Unit{})

def handle_key_event(is_key_down: Bool, is_restore_key: Bool, +world: U32, snapshot: U32) -> IO(Unit):
  match is_key_down:
    case True{}:
      handle_event(is_restore_key, world, snapshot)
    case False{}:
      IO.pure(Unit, Unit{})

@unsafe def scan_events(done: Bool, +index: U32, total: U32, +window: U32, +world: U32, snapshot: U32) -> IO(Unit):
  match done:
    case True{}:
      IO.pure(Unit, Unit{})
    case False{}:
      do IO<Unit>:
        kind: U32 <- IO.try(U32, Io.event_type(window, index))
        key: U32 <- IO.try(U32, Io.event_key(window, index))
        is_key_down: Bool = U32.is_eq(kind, 1)
        is_restore_key: Bool = U32.is_eq(key, 82)
        Unit <- handle_key_event(is_key_down, is_restore_key, world, snapshot)
        scan_events(U32.is_eq(U32.add(index, 1), total), U32.add(index, 1), total, window, world, snapshot)

@unsafe def run_loop(closed: Bool, +window: U32, +arena: U32, +gfx: U32, shader: U32, gpu_buffer: U32, +world: U32, snapshot: U32, +positions: U32, +velocities: U32, +colors: U32, +instances: U32, ecs_count: U32, draw_count: U32) -> IO(Unit):
  match closed:
    case True{}:
      IO.pure(Unit, Unit{})
    case False{}:
      do IO<Unit>:
        Unit <- IO.try(Unit, Arena.reset(arena))
        event_count: U32 <- IO.try(U32, Io.poll(window, arena))
        should_close: U32 <- IO.try(U32, Io.should_close(window))
        Unit <- update_instances(U32.is_eq(ecs_count, 0), 0, ecs_count, world, positions, velocities, colors, instances)
        Unit <- IO.try(Unit, Gfx.begin_frame(gfx, 0.025, 0.035, 0.06, 1.0))
        Unit <- IO.try(Unit, Gfx.draw_instanced(gfx, shader, gpu_buffer, draw_count))
        Unit <- IO.try(Unit, Gfx.end_frame(gfx))
        Unit <- scan_events(U32.is_eq(event_count, 0), 0, event_count, window, world, snapshot)
        run_loop(U32.is_eq(should_close, 1), window, arena, gfx, shader, gpu_buffer, world, snapshot, positions, velocities, colors, instances, ecs_count, draw_count)

def main() -> IO(Unit):
  do IO<Unit>:
    ecs_count: U32 = 2047
    draw_count: U32 = 10235
    +world: U32 <- IO.try(U32, Ecs.create_world())
    +positions: U32 <- IO.try(U32, Buffer.create(Buffer.BufferVec3{}, 2048))
    +velocities: U32 <- IO.try(U32, Buffer.create(Buffer.BufferVec3{}, 50000))
    +colors: U32 <- IO.try(U32, Buffer.create(Buffer.BufferF32{}, 2048))
    +instances: U32 <- IO.try(U32, Buffer.create(Buffer.BufferMat4{}, 10235))
    Unit <- finish_seed(U32.is_eq(ecs_count, 0), 0, ecs_count, world, positions, velocities, colors, instances)
    snapshot: U32 <- IO.try(U32, Ecs.world_snapshot(world))
    +transient: U32 <- IO.try(U32, Ecs.spawn(world))
    transient_slot: U32 <- IO.try(U32, Ecs.attach(world, transient, 3))
    IO.print("snapshot taken; transient entity slot=" ++ U32.show(transient_slot))
    +window: U32 <- IO.try(U32, Io.init(1280, 720, 0))
    +arena: U32 <- IO.try(U32, Arena.create(1048576))
    +gfx: U32 <- IO.try(U32, Gfx.init(window))
    shader: U32 <- IO.try(U32, Gfx.create_shader(gfx, "examples/gfx_ecs.vert", "examples/gfx_ecs.frag"))
    gpu_buffer: U32 <- IO.try(U32, Gfx.bind_instance_buffer(gfx, instances, 64))
    IO.print("bend-mem ECS instancing demo: 2047 ECS entities / 10235 GPU instances; press R to restore ECS snapshot")
    Unit <- run_loop(False{}, window, arena, gfx, shader, gpu_buffer, world, snapshot, positions, velocities, colors, instances, ecs_count, draw_count)
    Unit <- IO.try(Unit, Gfx.shutdown(gfx))
    Unit <- IO.try(Unit, Io.shutdown(window))
    Unit <- IO.try(Unit, Ecs.snapshot_destroy(snapshot))
    Unit <- IO.try(Unit, Ecs.destroy_world(world))
    Unit <- IO.try(Unit, Buffer.destroy(positions))
    Unit <- IO.try(Unit, Buffer.destroy(velocities))
    Unit <- IO.try(Unit, Buffer.destroy(colors))
    Unit <- IO.try(Unit, Buffer.destroy(instances))
    Unit <- IO.try(Unit, Arena.destroy(arena))
    IO.pure(Unit, Unit{})
