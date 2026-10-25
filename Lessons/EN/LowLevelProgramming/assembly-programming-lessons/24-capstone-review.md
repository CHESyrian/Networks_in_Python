# Lesson 24: Advanced Capstone and Review

## Learning objectives

- Integrate ABI discipline, PIC, data structures, and measurement in one deliverable
- Choose a scoped advanced project and finish it with tests and documentation
- Review the full Assembly course checklist honestly

## Prerequisites

Intermediate completed; exposure to ELF/PIC and at least one of SIMD, atomics, or `mmap`.

## Capstone options (pick one)

### A. SIMD string or numeric kernel

Implement a faster ASCII case conversion, `memchr`-style scan, or float sum with SIMD. Include:

- Scalar reference implementation
- SIMD implementation with tail handling
- Tests for correctness
- Optional `perf` comparison

### B. Shared library module

Package an Assembly hash or normalize routine as a `.so`, call it from C, document `LD_LIBRARY_PATH`/install, and ship a tiny demo.

### C. Bump allocator callable from C

Export `arena_init` / `arena_alloc` / `arena_reset` with a C header; tests allocate AST-like nodes and free with one reset.

### D. Word index v2

Extend the intermediate word-index project with SIMD normalize, a measured hot path, or parallel file reading (keep synchronization simple and correct).

## Deliverables

1. Source + build instructions (Makefile recommended)
2. Tests and how to run them
3. README: CPU requirements (SSE/AVX?), ABI notes, ownership, limits
4. Optional: short measurement table (scalar vs optimized)

## Full course checklist

**Beginner**

- [ ] Syscalls, registers, memory, branches, loops, procedures
- [ ] GDB basics; number-analyzer project

**Intermediate**

- [ ] System V ABI; modules; C interop
- [ ] Frames, PIC-friendly addressing, bit ops, dynamic structures
- [ ] Measurement habits; word-index project

**Advanced**

- [ ] ELF and shared libraries awareness
- [ ] Stack/red-zone discipline
- [ ] SIMD or atomics or mmap experiment with tests
- [ ] Capstone with documentation

## Practice

1. Write the README’s “non-goals” section first to control scope.
2. Land a scalar correct version before any SIMD/`lock` optimization.
3. Run tests under ASan when C drivers allocate memory.
4. List three bugs you nearly shipped and how tests caught them.

## Review questions

1. What separates a finished capstone from a pile of experimental snippets?
2. Why require a scalar reference beside a SIMD path?
3. Which ABI mistakes show up only when linking with C?
4. What will you measure to claim an optimization worked?

## Key ideas

Advanced Assembly is disciplined systems programming: clear contracts with the ABI and the OS, measured optimizations, and honest documentation of requirements and limits. The capstone is proof you can combine those habits end to end.
