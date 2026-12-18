import Base

type MathResult is Data:

MathInvalid{}

MathValid{value: Nat}

def is_power_of_two(n: Nat) -> Bool:

  match n:
    case 0n:
      False{}
    case 1n+p:
      match p:
        case 0n:
          True{}
        case 1n+q:
          remainder = Nat.mod(n, 2n)
          match remainder:
            case 0n:
              is_power_of_two(Nat.div(n, 2n))
            case 1n:
              False{}

def is_aligned(value: Nat, alignment: Nat) -> Bool:

  match alignment:
    case 0n:
      False{}
    case 1n+p:
      remainder = Nat.mod(value, alignment)
      match remainder:
        case 0n:
          True{}
        case 1n+r:
          False{}

def checked_add(a: Nat, b: Nat) -> MathResult:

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

def align_up(value: Nat, alignment: Nat) -> MathResult:

  match alignment:
    case 0n:
      MathInvalid{}
    case 1n+p:
      remainder = Nat.mod(value, alignment)
      match remainder:
        case 0n:
          MathValid{value}
        case 1n+r:
          increment = Nat.sub(alignment, remainder)
          checked_add(value, increment)

def is_in_bounds(offset: Nat, size: Nat, total: Nat) -> Bool:

  offset_valid = Nat.is_le(offset, total)
  match offset_valid:
    case False{}:
      False{}
    case True{}:
      remaining = Nat.sub(total, offset)
      Nat.is_le(size, remaining)
