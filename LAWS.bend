import Base
import ./src/math_mem.bend as MathMem

law checked_add_zero:
  {MathMem.checked_add(0n, 0n) == MathMem.MathValid{0n} : MathMem.MathResult}

law checked_add_small_values:
  {MathMem.checked_add(20n, 22n) == MathMem.MathValid{42n} : MathMem.MathResult}

law checked_mul_zero:
  {MathMem.checked_mul(0n, 17n) == MathMem.MathValid{0n} : MathMem.MathResult}

law checked_mul_small_values:
  {MathMem.checked_mul(6n, 7n) == MathMem.MathValid{42n} : MathMem.MathResult}

law align_up_rounds_to_boundary:
  {MathMem.align_up(17n, 8n) == MathMem.MathValid{24n} : MathMem.MathResult}

law align_up_preserves_aligned_value:
  {MathMem.align_up(16n, 8n) == MathMem.MathValid{16n} : MathMem.MathResult}

law is_in_bounds_accepts_last_exact_range:
  {MathMem.is_in_bounds(8n, 8n, 16n) == True{} : Bool}

law is_in_bounds_rejects_overrun:
  {MathMem.is_in_bounds(9n, 8n, 16n) == False{} : Bool}

law is_power_of_two_accepts_power:
  {MathMem.is_power_of_two(16n) == True{} : Bool}

law is_power_of_two_rejects_non_power:
  {MathMem.is_power_of_two(6n) == False{} : Bool}
