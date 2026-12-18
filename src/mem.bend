import Base

def alloc(size: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "./mem.c"

def zero(handle: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./mem.c"

def free(handle: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "./mem.c"
