# Lesson 10: Modular Assembly and C Interoperability

## Learning objectives

- Export and import symbols with `global` and `extern`
- Call Assembly functions from C and C functions from Assembly
- Link with GCC so the C runtime and libraries are available
- Prefer position-independent code (`default rel`) for modern Linux

## Prerequisites

Lesson 9 (ABI).

## Calling Assembly from C

**`add.asm`:**

```asm
default rel
global add_numbers

section .text
add_numbers:
    lea rax, [rdi + rsi]
    ret
```

**`main.c`:**

```c
#include <stdio.h>

long add_numbers(long left, long right);

int main(void)
{
    printf("%ld\n", add_numbers(20, 22));
    return 0;
}
```

Build:

```bash
nasm -felf64 add.asm -o add.o
gcc main.c add.o -o app
./app
```

Linking with `gcc` (instead of bare `ld`) pulls in the C runtime and standard libraries.

## Calling C from Assembly

```asm
default rel
extern puts
global main

section .rodata
    message db "Called from Assembly", 0

section .text
main:
    push rbp
    mov  rbp, rsp
    lea  rdi, [rel message]
    call puts
    xor  eax, eax
    pop  rbp
    ret
```

```bash
nasm -felf64 call_puts.asm -o call_puts.o
gcc call_puts.o -o call_puts
```

Follow the ABI exactly: arguments in the right registers, stack aligned, callee-saved registers preserved.

## Symbol visibility

- `global name` — export for the linker
- `extern name` — import from another object or library
- Labels without `global` are local to the file (NASM local labels often start with `.`)

## Position-independent code

`default rel` makes memory references RIP-relative by default, which is required for modern PIE executables and shared libraries. Prefer it for new code.

## Practice

1. Write `mul_add(a, b, c) = a*b + c` in Assembly; call it from C.
2. Call `printf` from Assembly with one integer argument (remember `al` = number of vector registers used — set `xor eax, eax` for no FP args).
3. Split a multi-procedure program into two `.asm` files; export only the public entry points.
4. Compare `ld` vs `gcc` as the linker when C library functions are involved.

## Review questions

1. Why link with `gcc` when calling `puts`?
2. What does `default rel` change?
3. How do you declare a C function for use from Assembly?
4. Which register holds the first argument when C calls your Assembly function?

## Key ideas

Modules communicate through the ABI and the linker. `global`/`extern` control visibility; GCC as the linker driver makes C interop straightforward.
