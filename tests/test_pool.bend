import Base
import ../src/pool.bend as Pool

def expect_failure_u32(result: Result<&1, &1, U32 & String, U32>) -> IO(Unit):
  match result:
    case Fail{error}:
      IO.pure(Unit, Unit{})
    case Done{value}:
      IO.die(Unit, 1, "expected pool operation to fail")

def expect_failure_unit(result: Result<&1, &1, U32 & String, Unit>) -> IO(Unit):
  match result:
    case Fail{error}:
      IO.pure(Unit, Unit{})
    case Done{value}:
      IO.die(Unit, 1, "expected pool operation to fail")

def check_equal_result(equal: Bool) -> IO(Unit):
  match equal:
    case True{}:
      IO.pure(Unit, Unit{})
    case False{}:
      IO.die(Unit, 1, "pool value mismatch")

def check_equal(actual: U32, expected: U32) -> IO(Unit):
  check_equal_result(U32.is_eq(actual, expected))

def check_not_equal_result(equal: Bool) -> IO(Unit):
  match equal:
    case False{}:
      IO.pure(Unit, Unit{})
    case True{}:
      IO.die(Unit, 1, "pool handle was reused without generation change")

def check_not_equal(actual: U32, expected: U32) -> IO(Unit):
  check_not_equal_result(U32.is_eq(actual, expected))

def main() -> IO(Unit):
  do IO<Unit>:
    bad_create : Result<&1, &1, U32 & String, U32> <- Pool.create(0, 4)
    Unit <- expect_failure_u32(bad_create)
    oversized_capacity : Result<&1, &1, U32 & String, U32> <- Pool.create(32, 2048)
    Unit <- expect_failure_u32(oversized_capacity)
    +pool : U32 <- IO.try(U32, Pool.create(32, 2))
    +first : U32 <- IO.try(U32, Pool.alloc(pool))
    +second : U32 <- IO.try(U32, Pool.alloc(pool))
    exhausted : Result<&1, &1, U32 & String, U32> <- Pool.alloc(pool)
    Unit <- expect_failure_u32(exhausted)
    Unit <- IO.try(Unit, Pool.free(pool, first))
    stale_free : Result<&1, &1, U32 & String, Unit> <- Pool.free(pool, first)
    Unit <- expect_failure_unit(stale_free)
    +replacement : U32 <- IO.try(U32, Pool.alloc(pool))
    Unit <- check_not_equal(replacement, first)
    Unit <- IO.try(Unit, Pool.free(pool, replacement))
    Unit <- IO.try(Unit, Pool.free(pool, second))
    invalid_free : Result<&1, &1, U32 & String, Unit> <- Pool.free(pool, 0)
    Unit <- expect_failure_unit(invalid_free)
    Unit <- IO.try(Unit, Pool.destroy(pool))
    stale_pool : Result<&1, &1, U32 & String, U32> <- Pool.alloc(pool)
    Unit <- expect_failure_u32(stale_pool)
    double_destroy : Result<&1, &1, U32 & String, Unit> <- Pool.destroy(pool)
    Unit <- expect_failure_unit(double_destroy)
    IO.pure(Unit, Unit{})
