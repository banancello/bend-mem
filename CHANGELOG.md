# Changelog

All notable changes to bend-mem are documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Baseline project license, changelog, and `llms.txt` documentation.

## [1.0.0-draft]

### Scope

- `README.md` describes the planned v1.0 scope: verifiable arena and pool
  allocators for Bend 2, a native system layer, buffer APIs, diagnostics, and
  testing.
- `native/mem_sys.h` defines the C API for raw allocation, deallocation, and
  zeroing, along with `BendMemStatus` result codes.
- PR #2 added `native/mem_sys.c` with platform-specific raw allocation and
  release for Windows and POSIX, plus memory zeroing.
- PR #2 added `Makefile` to build `build/mem_sys.o` and clean the build
  directory, and `build.bat` to build with MSVC or GCC on Windows.
