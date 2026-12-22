import Base

def init(width: U32, height: U32, title_id: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def init_vk(width: U32, height: U32, title_id: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def poll(window: U32, arena: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def should_close(window: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def delta_time(window: U32) -> IO(Result<&1, &1, U32 & String, F32>):
  import "../native/io_glfw.c"

def shutdown(window: U32) -> IO(Result<&1, &1, U32 & String, Unit>):
  import "../native/io_glfw.c"

def event_type(window: U32, index: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def event_key(window: U32, index: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def event_x(window: U32, index: U32) -> IO(Result<&1, &1, U32 & String, F32>):
  import "../native/io_glfw.c"

def event_y(window: U32, index: U32) -> IO(Result<&1, &1, U32 & String, F32>):
  import "../native/io_glfw.c"

def event_button(window: U32, index: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def event_action(window: U32, index: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def event_width(window: U32, index: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"

def event_height(window: U32, index: U32) -> IO(Result<&1, &1, U32 & String, U32>):
  import "../native/io_glfw.c"
