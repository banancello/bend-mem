import Base
import ../src/buffer.bend as Buffer

def expect_failure_u32(result: Result<&1, &1, U32 & String, U32>) -> IO(Unit):
  match result:
    case Fail{error}:
      IO.pure(Unit, Unit{})
    case Done{value}:
      IO.die(Unit, 1, "expected buffer operation to fail")

def expect_failure_unit(result: Result<&1, &1, U32 & String, Unit>) -> IO(Unit):
  match result:
    case Fail{error}:
      IO.pure(Unit, Unit{})
    case Done{value}:
      IO.die(Unit, 1, "expected buffer operation to fail")

def check_equal(actual: U32, expected: U32) -> IO(Unit):
  match U32.is_eq(actual, expected):
    case True{}:
      IO.pure(Unit, Unit{})
    case False{}:
      IO.die(Unit, 1, "buffer word mismatch")

def main() -> IO(Unit):
  do IO<Unit>:
    bad : Result<&1, &1, U32 & String, U32> <- Buffer.create(Buffer.BufferU32{}, 0)
    Unit <- expect_failure_u32(bad)
    +u32 : U32 <- IO.try(U32, Buffer.create(Buffer.BufferU32{}, 4))
    Unit <- IO.try(Unit, Buffer.write_word(u32, 0, 123))
    value : U32 <- IO.try(U32, Buffer.read_word(u32, 0))
    Unit <- check_equal(value, 123)
    bad_index : Result<&1, &1, U32 & String, U32> <- Buffer.read_word(u32, 4)
    Unit <- expect_failure_u32(bad_index)
    Unit <- IO.try(Unit, Buffer.destroy(u32))
    stale : Result<&1, &1, U32 & String, U32> <- Buffer.read_word(u32, 0)
    Unit <- expect_failure_u32(stale)
    +f32 : U32 <- IO.try(U32, Buffer.create(Buffer.BufferF32{}, 2))
    +vec3 : U32 <- IO.try(U32, Buffer.create(Buffer.BufferVec3{}, 2))
    +mat4 : U32 <- IO.try(U32, Buffer.create(Buffer.BufferMat4{}, 1))
    Unit <- IO.try(Unit, Buffer.write_word(f32, 1, 1065353216))
    fvalue : U32 <- IO.try(U32, Buffer.read_word(f32, 1))
    Unit <- check_equal(fvalue, 1065353216)
    Unit <- IO.try(Unit, Buffer.write_word(vec3, 2, 7))
    vvalue : U32 <- IO.try(U32, Buffer.read_word(vec3, 2))
    Unit <- check_equal(vvalue, 7)
    Unit <- IO.try(Unit, Buffer.write_word(mat4, 15, 9))
    mvalue : U32 <- IO.try(U32, Buffer.read_word(mat4, 15))
    Unit <- check_equal(mvalue, 9)
    Unit <- IO.try(Unit, Buffer.destroy(f32))
    Unit <- IO.try(Unit, Buffer.destroy(vec3))
    Unit <- IO.try(Unit, Buffer.destroy(mat4))
    IO.pure(Unit, Unit{})
