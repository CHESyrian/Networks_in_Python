# Advanced Assembly Programming Course

This course assumes strong knowledge of x86-64 instructions, NASM syntax, Linux system calls, the System V AMD64 ABI, C interoperability, stack frames, and GDB. Examples target **x86-64 Linux with NASM**.

## Learning goals

- Read and produce ELF object files and position-independent code.
- Implement ABI-safe low-level libraries and exception-free error paths.
- Use SIMD, bit-level algorithms, and architecture-aware optimization.
- Understand virtual memory, atomics, context switching, and system boundaries.
- Integrate Assembly with C and validate code with debuggers and profilers.

## Lessons

17. [ELF, Linkers, and Relocations](17-elf-linking.md)
18. [Position-Independent Code and Shared Libraries](18-pic-shared-libraries.md)
19. [Advanced ABI and Unwinding](19-advanced-abi-unwinding.md)
20. [SIMD Algorithms with SSE and AVX](20-simd-avx.md)
21. [Bit-Level Algorithms and Cryptographic Caution](21-bit-algorithms.md)
22. [Virtual Memory and Linux System Boundaries](22-virtual-memory.md)
23. [Atomics, Concurrency, and Performance Counters](23-atomics-concurrency.md)
24. [Advanced Capstone and Review](24-capstone-review.md)

## Engineering standard

Document preconditions, register effects, stack alignment, CPU feature requirements, memory ownership, and error behavior for every public routine. Compare optimized code with a reference implementation and test across representative inputs.
