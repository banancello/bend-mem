import Base

def init(width: U32, height: U32, title_id: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def poll(window: U32, arena: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def should_close(window: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def delta_time(window: U32) -> IO(Result<&1, &1, U32 & String, F32>):
  import "../native/io_glfw.c"

def shutdown(window: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "../native/io_glfw.c"
