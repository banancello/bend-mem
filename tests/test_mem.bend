import Base
import ../src/mem.bend as Mem

def expect_failure_u32(result: Result<&1, &1, U32 & String, U32>) -> IO(Unit):
  match result:
    case Fail{error}:
      IO.pure(Unit, Unit{})
    case Done{value}:
      IO.die(Unit, 1, "expected allocation to fail")

def expect_failure_unit(result: Result<&1, &1, U32 & String, Unit>) -> IO(Unit):
  match result:
    case Fail{error}:
      IO.pure(Unit, Unit{})
    case Done{value}:
      IO.die(Unit, 1, "expected memory operation to fail")

def main() -> IO(Unit):
  do IO<Unit>:
    bad : Result<&1, &1, U32 & String, U32> <- Mem.alloc(0)
    Unit <- expect_failure_u32(bad)
    +handle : U32 <- IO.try(U32, Mem.alloc(4096))
    Unit <- IO.try(Unit, Mem.zero(handle))
    Unit <- IO.try(Unit, Mem.free(handle))
    stale : Result<&1, &1, U32 & String, Unit> <- Mem.zero(handle)
    Unit <- expect_failure_unit(stale)
    double_free : Result<&1, &1, U32 & String, Unit> <- Mem.free(handle)
    Unit <- expect_failure_unit(double_free)
    +replacement : U32 <- IO.try(U32, Mem.alloc(64))
    stale_reused : Result<&1, &1, U32 & String, Unit> <- Mem.zero(handle)
    Unit <- expect_failure_unit(stale_reused)
    Unit <- IO.try(Unit, Mem.free(replacement))
    IO.pure(Unit, Unit{})
