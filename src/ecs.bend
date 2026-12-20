import Base

def Ecs.create_world() -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def Ecs.flush_world(world: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./ecs.c"

def Ecs.destroy_world(world: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./ecs.c"

def Ecs.spawn(world: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def Ecs.despawn(world: U32, entity: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./ecs.c"

def Ecs.is_alive(world: U32, entity: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def Ecs.slot(world: U32, entity: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def Ecs.attach(world: U32, entity: U32, comp_id: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def Ecs.detach(world: U32, entity: U32, comp_id: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./ecs.c"

def Ecs.has(world: U32, entity: U32, comp_id: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"

def Ecs.query_next(world: U32, start_slot: U32, req_lo: U32, req_hi: U32, exc_lo: U32, exc_hi: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./ecs.c"
