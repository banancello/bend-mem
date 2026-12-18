import Base

type MathResult is Data:
  MathInvalid{}
  MathValid{value: Nat}

def is_aligned(value: Nat, +alignment: Nat) -> Bool:

  match alignment:
    case 0n:
      False{}
    case 1n+p:
      remainder = Nat.mod(value, 1n+p)
      match remainder:
        case 0n:
          True{}
        case 1n+r:
          False{}

def checked_add(+a: Nat, +b: Nat) -> MathResult:

  a_ok = Nat.is_le(a, 4294967295n)
  match a_ok:
    case False{}:
      MathInvalid{}
    case True{}:
      b_ok = Nat.is_le(b, 4294967295n)
      match b_ok:
        case False{}:
          MathInvalid{}
        case True{}:
          limit = Nat.sub(4294967295n, b)
          within_limit = Nat.is_le(a, limit)
          match within_limit:
            case False{}:
              MathInvalid{}
            case True{}:
              MathValid{value: Nat.add(a, b)}

def align_up(+value: Nat, +alignment: Nat) -> MathResult:

  match alignment:
    case 0n:
      MathInvalid{}
    case 1n+p:
      remainder = Nat.mod(value, 1n+p)
      match remainder:
        case 0n:
          checked_add(value, 0n)
        case 1n+r:
          increment = Nat.sub(alignment, remainder)
          checked_add(value, increment)

def is_in_bounds(+offset: Nat, size: Nat, +total: Nat) -> Bool:

  offset_valid = Nat.is_le(offset, total)
  match offset_valid:
    case False{}:
      False{}
    case True{}:
      remaining = Nat.sub(total, offset)
      Nat.is_le(size, remaining)

def checked_mul(+a: Nat, +b: Nat) -> MathResult:

  a_ok = Nat.is_le(a, 4294967295n)
  match a_ok:
    case False{}:
      MathInvalid{}
    case True{}:
      b_ok = Nat.is_le(b, 4294967295n)
      match b_ok:
        case False{}:
          MathInvalid{}
        case True{}:
          a_is_zero = Nat.is_eq(a, 0n)
          match a_is_zero:
            case True{}:
              MathValid{value: 0n}
            case False{}:
              limit = Nat.div(4294967295n, a)
              within_limit = Nat.is_le(b, limit)
              match within_limit:
                case False{}:
                  MathInvalid{}
                case True{}:
                  MathValid{value: Nat.mul(a, b)}
