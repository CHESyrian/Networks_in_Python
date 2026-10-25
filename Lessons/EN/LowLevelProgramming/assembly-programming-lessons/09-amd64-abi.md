# Lesson 9: The System V AMD64 ABI

## Learning objectives

- Pass the first six integer/pointer arguments in the correct registers
- Return integer results in `rax`
- Distinguish caller-saved and callee-saved registers
- Keep the stack 16-byte aligned before `call`
- Read compiler-generated assembly to verify convention details

## Prerequisites

Beginner Assembly course completed.

## What an ABI is

An **application binary interface** defines how separately compiled units talk to each other: registers for arguments, stack layout, who saves what, and how values return. Linux x86-64 user programs follow the **System V AMD64 ABI**.

## Integer and pointer arguments

| Order | Register |
|-------|----------|
| 1 | `rdi` |
| 2 | `rsi` |
| 3 | `rdx` |
| 4 | `rcx` |
| 5 | `r8` |
| 6 | `r9` |

Further arguments go on the stack. Integer/pointer results return in `rax` (and `rdx` for 128-bit results).

```asm
; long add_three(long a, long b, long c)
add_three:
    lea rax, [rdi + rsi]
    add rax, rdx
    ret
```

## Caller-saved vs callee-saved

| Class | Registers | Responsibility |
|-------|-----------|----------------|
| Callee-saved | `rbx`, `rbp`, `r12`–`r15` | Callee must restore before `ret` if it uses them |
| Caller-saved | `rax`, `rcx`, `rdx`, `rsi`, `rdi`, `r8`–`r11` | Caller must save if it needs the value after a call |

`rsp` must be restored to its entry value before `ret`. `syscall` also clobbers `rcx` and `r11`.

## Stack alignment

Before a `call`, `rsp` must be 16-byte aligned. A `call` pushes an 8-byte return address, so on function entry `rsp` is misaligned by 8 relative to the pre-call alignment. Functions that call others typically `push rbp` or `sub rsp, 8` (or more) to re-align.

## Aggregates and floating point

Structures and floating-point arguments have classification rules (MEMORY, INTEGER, SSE, …). When interoperating with C, compile a small C example with `gcc -S -O0` and inspect rather than guessing.

## Practice

1. Implement `long max3(long, long, long)` and call it from another Assembly procedure.
2. Write a function that uses `rbx` as a loop counter and restores it correctly.
3. Deliberately break stack alignment, call a C library function, and observe the crash or GDB state.
4. Use `gcc -S` on a small C function and compare its prologue/argument use with your code.

## Review questions

1. Which register holds the third integer argument?
2. Who is responsible for preserving `r12` across a call?
3. Why does a `call` affect stack alignment?
4. Where does a 64-bit integer return value appear?

## Key ideas

The ABI is a contract. Follow argument registers, respect callee-saved registers, and keep the stack aligned. When unsure, let the C compiler show you a correct example.
