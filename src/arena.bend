import Base

type ArenaCheckpoint is Data:
  Checkpoint{arena_id: U32, offset: U32}

def Arena.create(capacity: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./arena.c"

def Arena.alloc(handle: U32, size: U32, alignment: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./arena.c"

def Arena.checkpoint(handle: U32) -> IO(Result<&1, &1, U32 & String, ArenaCheckpoint>):
  import "./arena.c"

def Arena.restore_raw(handle: U32, checkpoint_arena: U32, checkpoint_offset: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./arena.c"

def Arena.restore(handle: U32, checkpoint: ArenaCheckpoint) -> IO(Result<&1, &1, U32 & String, Unit>):
  match checkpoint:
    case Checkpoint{checkpoint_arena, checkpoint_offset}:
      Arena.restore_raw(handle, checkpoint_arena, checkpoint_offset)

def Arena.reset(handle: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./arena.c"

def Arena.destroy(handle: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./arena.c"
