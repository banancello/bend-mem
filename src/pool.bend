import Base

def create(block_size: U32, capacity: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./pool.c"

def alloc(handle: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./pool.c"

def free(handle: U32, block: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./pool.c"

def destroy(handle: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./pool.c"
