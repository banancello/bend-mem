import Base

type MathResult is Data:
  MathInvalid{}
  MathValid{value: Nat}

def is_power_of_two_loop(+fuel: Nat, +value: Nat, +remainder: Nat) -> Bool:

  match fuel:
    case 0n:
      False{}
    case 1n+p:
      match value:
        case 0n:
          False{}
        case 1n:
          True{}
        case 1n+r:
          match remainder:
            case 0n:
              is_power_of_two_loop(
                p,
                Nat.div(value, 2n),
                Nat.mod(Nat.div(value, 2n), 2n)
              )
            case 1n+q:
              False{}

def is_power_of_two(+value: Nat) -> Bool:

  is_power_of_two_loop(value, value, Nat.mod(value, 2n))

def is_aligned_remainder(remainder: Nat) -> Bool:

  match remainder:
    case 0n:
      True{}
    case 1n+r:
      False{}

def is_aligned(value: Nat, +alignment: Nat) -> Bool:

  match alignment:
    case 0n:
      False{}
    case 1n+p:
      is_aligned_remainder(Nat.mod(value, 1n+p))

def checked_add_limit(+a: Nat, +b: Nat, within_limit: Bool) -> MathResult:

  match within_limit:
    case False{}:
      MathInvalid{}
    case True{}:
      MathValid{Nat.add(a, b)}

def checked_add_b(+a: Nat, +b: Nat, b_ok: Bool) -> MathResult:

  match b_ok:
    case False{}:
      MathInvalid{}
    case True{}:
      limit = Nat.sub(4294967295n, b)
      checked_add_limit(a, b, Nat.is_le(a, limit))

def checked_add_a(+a: Nat, +b: Nat, a_ok: Bool) -> MathResult:

  match a_ok:
    case False{}:
      MathInvalid{}
    case True{}:
      checked_add_b(a, b, Nat.is_le(b, 4294967295n))

def checked_add(+a: Nat, +b: Nat) -> MathResult:

  checked_add_a(a, b, Nat.is_le(a, 4294967295n))

def align_up_remainder(+value: Nat, +alignment: Nat, +remainder: Nat) -> MathResult:

  match remainder:
    case 0n:
      checked_add(value, 0n)
    case 1n+r:
      increment = Nat.sub(alignment, remainder)
      checked_add(value, increment)

def align_up(+value: Nat, +alignment: Nat) -> MathResult:

  match alignment:
    case 0n:
      MathInvalid{}
    case 1n+p:
      align_up_remainder(value, alignment, Nat.mod(value, 1n+p))

def is_in_bounds_offset(offset: Nat, size: Nat, total: Nat, offset_valid: Bool) -> Bool:

  match offset_valid:
    case False{}:
      False{}
    case True{}:
      remaining = Nat.sub(total, offset)
      Nat.is_le(size, remaining)

def is_in_bounds(+offset: Nat, size: Nat, +total: Nat) -> Bool:

  is_in_bounds_offset(offset, size, total, Nat.is_le(offset, total))

def checked_mul_limit(+a: Nat, +b: Nat, within_limit: Bool) -> MathResult:

  match within_limit:
    case False{}:
      MathInvalid{}
    case True{}:
      MathValid{Nat.mul(a, b)}

def checked_mul_nonzero(+a: Nat, +b: Nat) -> MathResult:

  limit = Nat.div(4294967295n, a)
  checked_mul_limit(a, b, Nat.is_le(b, limit))

def checked_mul_zero(+a: Nat, +b: Nat, a_is_zero: Bool) -> MathResult:

  match a_is_zero:
    case True{}:
      MathValid{0n}
    case False{}:
      checked_mul_nonzero(a, b)

def checked_mul_b(+a: Nat, +b: Nat, b_ok: Bool) -> MathResult:

  match b_ok:
    case False{}:
      MathInvalid{}
    case True{}:
      checked_mul_zero(a, b, Nat.is_eq(a, 0n))

def checked_mul_a(+a: Nat, +b: Nat, a_ok: Bool) -> MathResult:

  match a_ok:
    case False{}:
      MathInvalid{}
    case True{}:
      checked_mul_b(a, b, Nat.is_le(b, 4294967295n))

def checked_mul(+a: Nat, +b: Nat) -> MathResult:

  checked_mul_a(a, b, Nat.is_le(a, 4294967295n))
