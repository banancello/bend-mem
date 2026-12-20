import Base

def create_world() -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def flush_world(world: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./ecs.c"

def destroy_world(world: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./ecs.c"

def spawn(world: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def despawn(world: U32, entity: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./ecs.c"

def is_alive(world: U32, entity: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def slot(world: U32, entity: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  entity_slot(world, entity)

def entity_slot(world: U32, entity: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def attach(world: U32, entity: U32, comp_id: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def detach(world: U32, entity: U32, comp_id: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./ecs.c"

def has(world: U32, entity: U32, comp_id: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  has_component(world, entity, comp_id)

def has_component(world: U32, entity: U32, comp_id: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def query_next(world: U32, start_slot: U32, req_lo: U32, req_hi: U32, exc_lo: U32, exc_hi: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"
