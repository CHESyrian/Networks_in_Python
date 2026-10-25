# Lesson 18: Position-Independent Code and Shared Libraries

## Learning objectives

- Write PIC-friendly Assembly with `default rel` and RIP-relative addressing
- Build a shared library (`.so`) from Assembly and call it from C
- Explain why shared libraries and modern executables prefer position-independent code
- Use `LD_LIBRARY_PATH` or rpath appropriately during development

## Prerequisites

System V ABI, modules with C, and basic ELF awareness.

## Why PIC?

**Position-independent code** can run correctly regardless of the absolute load address. That enables:

- **ASLR** (Address Space Layout Randomization) for security
- **Shared libraries** mapped once and used by many processes at different addresses

```asm
default rel

section .data
    msg db "hello from lib", 0

section .text
global greet
greet:
    lea rdi, [rel msg]    ; RIP-relative address of msg
    ; ... call puts or return pointer in rax
    ret
```

Avoid absolute addresses baked into instructions when the load base can change.

## Building a shared library

```bash
nasm -felf64 libgreet.asm -o libgreet.o
gcc -shared -o libgreet.so libgreet.o
gcc main.c -L. -lgreet -o app
LD_LIBRARY_PATH=. ./app
```

Notes:

- `-shared` produces a `.so`
- `-L.` adds the current directory to the library search path at link time
- At **run** time the dynamic loader must still find the `.so` (`LD_LIBRARY_PATH`, installed path, or rpath)

## GOT and PLT (conceptual)

Calls into shared libraries often go through the **Procedure Linkage Table (PLT)** and addresses may be loaded via the **Global Offset Table (GOT)**. You do not need to author these by hand in NASM for ordinary calls—the tools emit them—but recognizing the names in `objdump` helps when debugging.

## PIE executables

Many distributions default to **position-independent executables**. Prefer `default rel` and linking via `gcc` so flags stay consistent with the platform.

## Practice

1. Export one Assembly function from a `.so`; call it from a small C `main`.
2. Inspect with `readelf -d` for `NEEDED` and dynamic symbols (`readelf -s` / `nm -D`).
3. Remove `LD_LIBRARY_PATH` and observe the loader error; fix by installing or setting rpath for learning.
4. Convert a non-PIC absolute `mov rsi, msg` style reference to `lea rsi, [rel msg]`.
5. Compare `objdump -d` of a static call vs a call into a shared library.

## Review questions

1. What problem does PIC solve for shared libraries?
2. Why is `lea reg, [rel label]` preferred over materializing absolute addresses?
3. What does `LD_LIBRARY_PATH` affect—link time or run time?
4. What is the role of the PLT at a high level?

## Key ideas

PIC enables shared libraries and ASLR-friendly programs. Use RIP-relative addressing by default, build `.so` files with `-shared`, and understand how the dynamic loader finds dependencies.
