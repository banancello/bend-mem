import Base
import ../src/buffer.bend as Buffer

def run_case(+count: U32) -> IO(Unit):
  do IO<Unit>:
    started: Nat <- IO.now()
    positions: U32 <- IO.try(U32, Buffer.create(Buffer.BufferVec3{}, count))
    velocities: U32 <- IO.try(U32, Buffer.create(Buffer.BufferVec3{}, count))
    finished: Nat <- IO.now()
    elapsed: Nat = Nat.sub(finished, started)
    bytes: Nat = Nat.mul(U32.to_nat(count), 24n)
    IO.print(
      "particles=" ++ U32.show(count) ++
      " payload_bytes=" ++ Nat.show(bytes) ++
      " allocation_time_ms=" ++ Nat.show(elapsed)
    )
    Unit <- IO.try(Unit, Buffer.destroy(positions))
    Unit <- IO.try(Unit, Buffer.destroy(velocities))
    return Unit{}

def run_large(result: Result<&1, &1, U32 & String, String>) -> IO(Unit):
  match result:
    case Done{value}:
      run_case(50000000)
    case Fail{error}:
      IO.pure(Unit, Unit{})

def main() -> IO(Unit):
  do IO<Unit>:
    Unit <- run_case(100000)
    Unit <- run_case(1000000)
    large: Result<&1, &1, U32 & String, String> <- IO.get_env("BEND_MEM_BENCH_50M")
    Unit <- run_large(large)
    return Unit{}
