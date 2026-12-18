# bend-mem

Verifiable arena and fixed-size pool allocators for Bend 2. Target release: **1.0**.

## Release 1.0 architecture

- `src/*.bend` exposes the Bend-facing APIs and pure mathematical helpers.
- `src/*.c` implements the C FFI for arena, pool, typed buffers, and memory operations.
- `native/mem_sys.c` provides the operating-system allocation layer.
- `native/mem_handle.c` owns the opaque numeric-handle table used by the C FFI.
- `tests/` contains Bend-level and native C tests.
- `LAWS.bend` states mathematical laws for the pure math module; `PROOF.bend` contains their Bend proofs.
- `examples/particles_bench.bend` measures allocation of a structure-of-arrays particle layout.

## APIs

- **Arena:** linear allocation with power-of-two alignment validation, checkpoint/restore, reset, and destruction.
- **Pool:** fixed-size slots, free-stack allocation, generational block handles, double-free protection, and generation retirement.
- **Typed buffers:** bounds-checked U32, F32, Vec3, and Mat4 component access.
- **Native memory:** raw allocation, zeroing, reading, writing, and freeing through opaque handles.

## Formal properties

The proof suite is checked with **Bend 2.0.41** using `bend PROOF.bend`. It proves the stated concrete mathematical laws for `checked_add`, `checked_mul`, `align_up`, `is_in_bounds`, and `is_power_of_two`, covering zero identities, aligned-value preservation, exact bounds, and power-of-two classification. Nonzero overflow and rounding behavior are covered by runtime unit tests, not claimed as universal theorems.

The normal Bend proof checker accepts these exact laws. Bend 2.0.41's optional `--verdict` kernel currently reports `out of fuel` on the `checked_add` proof because of the U32 maximum constant; this release does not claim independent kernel verification. The laws do not prove C FFI behavior, pointer validity, allocator correctness, operating-system calls, or physical memory availability. Those layers are covered by native and integration tests.

## Build and verification

- `make test`: native tests, Bend unit tests, and the Bend proof checker (requires Bend 2.0.41).
- `make bench`: run the 100,000- and 1,000,000-particle allocation cases.
- `BEND_MEM_BENCH_50M=1 make bench`: additionally run the 50,000,000-particle case.
- `build.bat`: run native checks and the Bend suite through WSL.
- `build.bat bench`: run the particle benchmark through WSL; set `BEND_MEM_BENCH_50M=1` to include 50,000,000 particles.

The particle layout uses two `BufferVec3` buffers (positions and velocities), for a requested payload of 24 bytes per particle. The benchmark reports the requested payload size and allocation time; it is not a physical-RAM or throughput benchmark.

## Known limitations

- Formal proofs cover only the explicit pure-function laws in `LAWS.bend`; they are not a proof of the whole allocator or FFI system.
- The benchmark measures buffer allocation time and requested payload bytes, not particle simulation throughput or resident physical memory.
- Thread safety and multi-size pools are outside the 1.0 scope.
- Bend 2.0.41 is run in Linux CI; Windows uses WSL for Bend tests and proofs.
