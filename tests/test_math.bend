import Base
import ../src/math_mem.bend as MathMem

def is_valid_value(result: MathMem.MathResult, expected: Nat) -> Bool:

  match result:
    case MathMem.MathInvalid{}:
      False{}
    case MathMem.MathValid{value}:
      Nat.is_eq(value, expected)

def is_invalid(result: MathMem.MathResult) -> Bool:

  match result:
    case MathMem.MathInvalid{}:
      True{}
    case MathMem.MathValid{value}:
      False{}

def test_power_of_two() -> Bool:

  Bool.and(
    MathMem.is_power_of_two(1n),
    Bool.and(
      MathMem.is_power_of_two(2n),
      Bool.and(
        MathMem.is_power_of_two(1024n),
        Bool.and(
          Bool.not(MathMem.is_power_of_two(0n)),
          Bool.and(
            Bool.not(MathMem.is_power_of_two(3n)),
            Bool.not(MathMem.is_power_of_two(6n))
          )
        )
      )
    )
  )

def test_alignment() -> Bool:

  Bool.and(
    MathMem.is_aligned(16n, 8n),
    Bool.and(
      MathMem.is_aligned(0n, 8n),
      Bool.and(
        Bool.not(MathMem.is_aligned(17n, 8n)),
        Bool.not(MathMem.is_aligned(8n, 0n))
      )
    )
  )

def test_checked_add() -> Bool:

  Bool.and(
    is_valid_value(MathMem.checked_add(20n, 22n), 42n),
    Bool.and(
      is_valid_value(MathMem.checked_add(4294967294n, 1n), 4294967295n),
      is_invalid(MathMem.checked_add(4294967295n, 1n))
    )
  )


def test_checked_mul() -> Bool:

  Bool.and(
    is_valid_value(MathMem.checked_mul(6n, 7n), 42n),
    Bool.and(
      is_valid_value(MathMem.checked_mul(4294967295n, 1n), 4294967295n),
      Bool.and(
        is_invalid(MathMem.checked_mul(4294967295n, 2n)),
        is_invalid(MathMem.checked_mul(Nat.add(4294967295n, 1n), 0n))
      )
    )
  )

def test_align_up() -> Bool:

  Bool.and(
    is_valid_value(MathMem.align_up(17n, 8n), 24n),
    Bool.and(
      is_valid_value(MathMem.align_up(16n, 8n), 16n),
      Bool.and(
        is_invalid(MathMem.align_up(1n, 0n)),
        is_invalid(MathMem.align_up(4294967295n, 8n))
      )
    )
  )

def test_bounds() -> Bool:

  Bool.and(
    MathMem.is_in_bounds(8n, 8n, 16n),
    Bool.and(
      MathMem.is_in_bounds(16n, 0n, 16n),
      Bool.and(
        Bool.not(MathMem.is_in_bounds(9n, 8n, 16n)),
        Bool.not(MathMem.is_in_bounds(17n, 0n, 16n))
      )
    )
  )

def finish_tests(passed: Bool) -> IO(Unit):

  match passed:
    case True{}:
      IO.pure(Unit, Unit{})
    case False{}:
      IO.die(Unit, 1, "math tests failed")

def main() -> IO(Unit):

  finish_tests(
    Bool.and(
      test_power_of_two(),
      Bool.and(
        test_alignment(),
        Bool.and(
          test_checked_add(),
          Bool.and(test_checked_mul(), Bool.and(test_align_up(), test_bounds()))
        )
      )
    )
  )
