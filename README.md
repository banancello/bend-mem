
# bend-mem
Verifiable Arena and Pool allocators for Bend 2 (target release: **1.0**).

## Scope (v1.0)
- **Arena allocator:** linear allocations, alignment, checkpoint/restore, O(1) reset, and `destroy`.
- **Pool allocator:** fixed-size slots, free-list, generational handles, double-free protection, and explicit generation-overflow handling.
- **Verified math core (`src/math_mem.bend`):** alignment calculations, overflow checks, and bounds validation.
- **Native system layer (`native/mem_sys.c`):** raw block allocation and deallocation for Windows and Linux.
- **Buffer API (`src/buffer.bend`):** bounds-checked read/write access for `U32`, `F32`, `Vec3`, and `Mat4`.
- **Diagnostics & testing:** basic counters in `src/stats.bend`, debug checks, unit/integration tests, and reproducible benchmarks.

## Guarantees & Boundaries
- Formal checks in `LAWS.bend` and `PROOF.bend` cover only the mathematical invariants and abstract state transitions actually modeled in Bend.
- C FFI, OS system calls, external pointer lifetimes, and GPU interoperability are validated through separate tests and contracts — they are not claimed as formally proven.
- Thread safety, GPU Zero-Copy, and multi-size pools are out of scope for 1.0 (planned for 1.1+).

## Repository Layout
- `native/` — `mem_sys.h`, `mem_sys.c`
- `src/` — `math_mem.bend`, `arena.bend`, `pool.bend`, `buffer.bend`, `stats.bend`
- `tests/` — unit, allocator, buffer, and FFI tests
- `examples/` — `particles_bench.bend`
- `LAWS.bend`, `PROOF.bend`, `llms.txt`, `Makefile`, `build.bat`

## Status
Repository initialized. Building out the v1.0 baseline.
