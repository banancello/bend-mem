import Base
import ./LAWS.bend as Laws
import ./src/math_mem.bend as MathMem

def Laws.checked_add_zero():
  {MathMem.checked_add(0n, 0n) == MathMem.MathValid{0n} : MathMem.MathResult}:
  {==}

def Laws.checked_add_overflow():
  {MathMem.checked_add(4294967295n, 1n) == MathMem.MathInvalid{} : MathMem.MathResult}:
  {==}

def Laws.checked_mul_zero():
  {MathMem.checked_mul(0n, 4294967295n) == MathMem.MathValid{0n} : MathMem.MathResult}:
  {==}

def Laws.checked_mul_overflow():
  {MathMem.checked_mul(4294967295n, 2n) == MathMem.MathInvalid{} : MathMem.MathResult}:
  {==}

def Laws.align_up_rounds_to_boundary():
  {MathMem.align_up(17n, 8n) == MathMem.MathValid{24n} : MathMem.MathResult}:
  {==}

def Laws.align_up_preserves_aligned_value():
  {MathMem.align_up(16n, 8n) == MathMem.MathValid{16n} : MathMem.MathResult}:
  {==}

def Laws.is_in_bounds_accepts_last_exact_range():
  {MathMem.is_in_bounds(8n, 8n, 16n) == True{} : Bool}:
  {==}

def Laws.is_in_bounds_rejects_overrun():
  {MathMem.is_in_bounds(9n, 8n, 16n) == False{} : Bool}:
  {==}

def Laws.is_power_of_two_accepts_power():
  {MathMem.is_power_of_two(1024n) == True{} : Bool}:
  {==}

def Laws.is_power_of_two_rejects_non_power():
  {MathMem.is_power_of_two(6n) == False{} : Bool}:
  {==}
