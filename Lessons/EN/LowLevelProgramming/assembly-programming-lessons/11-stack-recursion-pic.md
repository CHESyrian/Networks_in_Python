# Lesson 11: Stack Frames, Recursion, and Position Independence

## Learning objectives

- Build a standard stack frame with `rbp`
- Allocate local variables on the stack
- Write a recursive procedure that respects the ABI
- Use RIP-relative addressing (`default rel`, `lea reg, [rel label]`)

## Stack frames

```asm
my_proc:
    push rbp
    mov  rbp, rsp
    sub  rsp, 32          ; locals / alignment
    ; ... body ...
    mov  rsp, rbp
    pop  rbp
    ret
```

Locals are addressed as `[rbp - offset]`. Arguments beyond the sixth appear at positive offsets from `rbp` (after the saved `rbp` and return address).

## Recursion

Each call gets its own frame. Ensure:

- Callee-saved registers restored
- Stack aligned before nested `call`
- Base case does not recurse
- Depth is bounded (stack size is finite)

Example sketch — factorial (educational; iterative is finer for production):

```asm
; rdi = n, returns n! in rax (n small)
factorial:
    push rbp
    mov  rbp, rsp
    cmp  rdi, 1
    jle  .base
    push rdi
    dec  rdi
    call factorial
    pop  rdi
    imul rax, rdi
    jmp  .done
.base:
    mov  rax, 1
.done:
    pop  rbp
    ret
```

## Position-independent addressing

```asm
default rel

section .data
    msg db "hi", 0

section .text
    lea rsi, [rel msg]    ; address of msg, PIC-safe
```

Avoid absolute addresses in code that may be loaded at varying bases.

## Practice

1. Write a procedure with two local quadwords; store values and read them back.
2. Implement iterative factorial (preferred) and recursive factorial; compare.
3. Convert a program that used absolute `mov rsi, msg` to `lea rsi, [rel msg]`.
4. Draw the stack layout for a call with seven integer arguments.

## Review questions

1. What do `push rbp` / `mov rbp, rsp` establish?
2. Why must recursion have a clear base case?
3. What does `lea rsi, [rel msg]` compute?
4. Where is the return address relative to `rbp` on entry after the prologue?

## Key ideas

Frames organize locals and saved registers. Recursion is just nested calls with separate frames — manage depth and the ABI carefully. Prefer RIP-relative addressing for portable code.
