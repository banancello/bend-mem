import Base
import ../src/arena.bend as Arena

def expect_failure_u32(result: Result<&1, &1, U32 & String, U32>) -> IO(Unit):

  match result:
    case Fail{error}:
      IO.pure(Unit, Unit{})
    case Done{value}:
      IO.die(Unit, 1, "expected arena operation to fail")

def expect_failure_unit(result: Result<&1, &1, U32 & String, Unit>) -> IO(Unit):

  match result:
    case Fail{error}:
      IO.pure(Unit, Unit{})
    case Done{value}:
      IO.die(Unit, 1, "expected arena operation to fail")

def check_offset_result(equal: Bool) -> IO(Unit):

  match equal:
    case True{}:
      IO.pure(Unit, Unit{})
    case False{}:
      IO.die(Unit, 1, "arena offset mismatch")

def check_offset(actual: U32, expected: U32) -> IO(Unit):

  check_offset_result(U32.is_eq(actual, expected))

def main() -> IO(Unit):

  do IO<Unit>:
    bad_create : Result<&1, &1, U32 & String, U32> <- Arena.create(0)
    Unit <- expect_failure_u32(bad_create)
    +handle : U32 <- IO.try(U32, Arena.create(256))
    first : U32 <- IO.try(U32, Arena.alloc(handle, 3, 1))
    Unit <- check_offset(first, 0)
    second : U32 <- IO.try(U32, Arena.alloc(handle, 8, 8))
    Unit <- check_offset(second, 8)
    +checkpoint : Arena.ArenaCheckpoint <- IO.try(Arena.ArenaCheckpoint, Arena.checkpoint(handle))
    third : U32 <- IO.try(U32, Arena.alloc(handle, 16, 16))
    Unit <- check_offset(third, 16)
    Unit <- IO.try(Unit, Arena.restore(handle, checkpoint))
    fourth : U32 <- IO.try(U32, Arena.alloc(handle, 16, 16))
    Unit <- check_offset(fourth, 16)
    bad_alignment_zero : Result<&1, &1, U32 & String, U32> <- Arena.alloc(handle, 4, 0)
    Unit <- expect_failure_u32(bad_alignment_zero)
    bad_alignment_three : Result<&1, &1, U32 & String, U32> <- Arena.alloc(handle, 4, 3)
    Unit <- expect_failure_u32(bad_alignment_three)
    bad_alignment_six : Result<&1, &1, U32 & String, U32> <- Arena.alloc(handle, 4, 6)
    Unit <- expect_failure_u32(bad_alignment_six)
    bad_size : Result<&1, &1, U32 & String, U32> <- Arena.alloc(handle, 0, 1)
    Unit <- expect_failure_u32(bad_size)
    exhausted : Result<&1, &1, U32 & String, U32> <- Arena.alloc(handle, 256, 1)
    Unit <- expect_failure_u32(exhausted)
    +other : U32 <- IO.try(U32, Arena.create(64))
    cross_restore : Result<&1, &1, U32 & String, Unit> <- Arena.restore(other, checkpoint)
    Unit <- expect_failure_unit(cross_restore)
    Unit <- IO.try(Unit, Arena.reset(handle))
    future_restore : Result<&1, &1, U32 & String, Unit> <- Arena.restore(handle, checkpoint)
    Unit <- expect_failure_unit(future_restore)
    after_reset : U32 <- IO.try(U32, Arena.alloc(handle, 4, 4))
    Unit <- check_offset(after_reset, 0)
    Unit <- IO.try(Unit, Arena.destroy(handle))
    stale_handle : Result<&1, &1, U32 & String, Unit> <- Arena.reset(handle)
    Unit <- expect_failure_unit(stale_handle)
    double_destroy : Result<&1, &1, U32 & String, Unit> <- Arena.destroy(handle)
    Unit <- expect_failure_unit(double_destroy)
    replacement : U32 <- IO.try(U32, Arena.create(32))
    stale_reused : Result<&1, &1, U32 & String, Unit> <- Arena.reset(handle)
    Unit <- expect_failure_unit(stale_reused)
    Unit <- IO.try(Unit, Arena.destroy(replacement))
    Unit <- IO.try(Unit, Arena.destroy(other))
    IO.pure(Unit, Unit{})
