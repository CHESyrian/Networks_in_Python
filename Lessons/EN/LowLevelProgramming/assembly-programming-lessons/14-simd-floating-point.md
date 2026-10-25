# Lesson 14: SIMD and Floating-Point Basics

## Learning objectives

- Move scalar SSE/AVX floating-point values with `movsd` / `movss`
- Perform basic scalar FP arithmetic
- Understand that XMM/YMM registers are used for FP and SIMD
- Know where to look for vectorized algorithms (later advanced lessons)

## Scalar floating point (SSE2)

x86-64 uses XMM registers for scalar double/float in the System V ABI.

```asm
section .data
    a dq 3.5
    b dq 2.0

section .text
    movsd xmm0, [rel a]
    movsd xmm1, [rel b]
    addsd xmm0, xmm1      ; xmm0 = 5.5
    mulsd xmm0, xmm1      ; ...
```

Common scalar instructions: `addsd`, `subsd`, `mulsd`, `divsd`, `sqrtsd`, `ucomisd` (compare).

Float (32-bit) variants use `s` instead of `d`: `movss`, `addss`, …

## ABI note for FP arguments

Floating-point arguments are passed in `xmm0`–`xmm7`. When calling a variadic C function (e.g. `printf`), set `al` to the number of XMM registers used.

## SIMD preview

Packed operations process multiple elements per instruction (e.g. `addpd` — two doubles). Full SIMD algorithms appear in the advanced track (SSE/AVX).

## Practice

1. Add two doubles stored in `.data` and store the result.
2. Compute the average of four doubles.
3. Call `printf` from Assembly to print a double (set up `al` correctly).
4. Compare two doubles and branch with `ucomisd` + conditional jumps.

## Review questions

1. Which registers pass floating-point arguments under the System V ABI?
2. What is the difference between `movsd` and `movss`?
3. Why must `al` be set when calling `printf` with floating-point arguments?
4. What does “packed” mean for SIMD instructions?

## Key ideas

Scalar FP uses XMM registers and SSE2 instructions. Follow the ABI for argument passing, and treat full vectorization as a separate skill built on these basics.
