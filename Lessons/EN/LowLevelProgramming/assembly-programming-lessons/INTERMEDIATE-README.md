# Intermediate Assembly Programming Course

This course continues the beginner NASM course and targets **x86-64 Linux using NASM syntax**. You should already understand registers, memory operands, flags, jumps, loops, procedures, Linux system calls, and basic GDB use.

## Learning goals

By the end of this course, you should be able to:

- Follow the System V AMD64 calling convention.
- Design multi-file Assembly programs with clear interfaces.
- Work safely with stack frames, recursion, and position-independent addresses.
- Implement dynamic data structures and algorithms.
- Call C library functions and expose Assembly functions to C.
- Understand SIMD concepts and measure performance.
- Diagnose ABI violations, memory bugs, and data races at a practical level.

## Lessons

9. [The System V AMD64 ABI](09-amd64-abi.md)
10. [Modular Assembly and C Interoperability](10-modules-and-c.md)
11. [Stack Frames, Recursion, and Position Independence](11-stack-recursion-pic.md)
12. [Bit Manipulation and Integer Algorithms](12-bit-manipulation.md)
13. [Dynamic Data Structures](13-dynamic-data-structures.md)
14. [SIMD and Floating-Point Basics](14-simd-floating-point.md)
15. [Performance Measurement and Optimization](15-performance-optimization.md)
16. [Concurrency, Atomics, and Final Project](16-concurrency-project.md)

## Build conventions

Use debug information and strict warnings where applicable:

```bash
nasm -felf64 -g -F dwarf module.asm -o module.o
ld module.o -o program
```

For C interoperability, compile C separately and link with GCC so the correct runtime and libraries are included.

## Final project

Build a dynamically sized command-line word index. It should read text, normalize words, maintain a hash table of word counts, sort the results, and expose selected performance-critical routines in Assembly.
