# Lesson 5.3 — C and the Machine-Level Model

**Module:** 5 – Low-Level Programming and Machine Code  
**Chapter:** 20  
**Estimated Time:** 180–210 minutes  
**Level:** Intermediate → Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Map C data types onto their typical sizes and representations on a 64-bit platform.
2. Explain how pointers, arrays and pointer arithmetic are implemented.
3. Describe the memory layout of structures (including padding and alignment).
4. Understand stack frames, the frame pointer, and the allocation of local variables.
5. Distinguish the stack from the heap and the basic operations of dynamic allocation.
6. State the main rules of the System V AMD64 calling convention.
7. Recognise that undefined behaviour in C gives the compiler licence to make surprising transformations.

---

## Prerequisites

- Lessons 5.1 and 5.2
- Working knowledge of C syntax

---

## 1. C Data Types and Their Representation

Typical sizes on Linux x86-64 (LP64 model):

| C type          | Size (bytes) | Notes |
|-----------------|--------------|-------|
| `char`          | 1            |        |
| `short`         | 2            |        |
| `int`           | 4            |        |
| `long`          | 8            |        |
| `long long`     | 8            |        |
| `float`         | 4            | IEEE-754 single |
| `double`        | 8            | IEEE-754 double |
| pointer / `size_t` | 8         |        |

Signed integers use two’s complement; the exact range follows from the bit width.  
The C standard only imposes relative size constraints; the values above are platform conventions.

---

## 2. Pointers and Addresses

A pointer is simply an integer that holds a virtual address.  
Dereferencing a pointer (`*p`) generates a load or store at that address.  
The type of the pointer tells the compiler the size of the object and the scaling for pointer arithmetic.

```c
int *p = &x;      // p holds the address of x
*p = 42;          // store 42 at that address
p++;              // p ← p + sizeof(int)
```

---

## 3. Arrays and Pointer Arithmetic

An array name in most expressions decays to a pointer to its first element.  
The expression `a[i]` is defined to be identical to `*(a+i)`.

Because of scaling, the assembly for `a[i]` on an array of 4-byte integers typically multiplies `i` by 4 (or uses a scaled-index addressing mode).

---

## 4. Structures and Memory Layout

Members of a `struct` are laid out in declaration order, subject to **alignment** constraints:

- A field of type T is normally placed at an offset that is a multiple of `alignof(T)`.
- The compiler may insert padding bytes between fields and at the end of the structure so that arrays of the structure remain correctly aligned.

```c
struct S {
    char  c;      // offset 0
    // 3 bytes padding
    int   i;      // offset 4
    char  d;      // offset 8
    // 3 bytes padding
};                // sizeof(S) == 12
```

The exact layout can be examined with `offsetof` or by looking at the generated assembly.

---

## 5. Stack Frames

Each active function call occupies a **stack frame** that typically contains:

- Return address (pushed by `call`)
- Saved frame pointer (previous %rbp)
- Local variables and spilled registers
- Outgoing arguments that did not fit in registers

![Typical stack frame](../diagrams/20-stack-frame.png)

The frame pointer (%rbp) provides a stable base for addressing local variables even while the stack pointer moves. Many optimised functions omit the frame pointer and address locals relative to %rsp.

---

## 6. The Heap and Dynamic Allocation

The **heap** is a region of the virtual address space managed by the memory allocator (`malloc` / `free`, `new` / `delete`, etc.).

- Allocation requests are satisfied from free chunks or by extending the heap (via `brk`/`sbrk` or `mmap`).
- The allocator maintains metadata (size, free lists, bins, \ldots) that is invisible to ordinary C code.
- Use-after-free, double-free and buffer overflows on the heap are classic sources of security vulnerabilities.

---

## 7. Function Calling Conventions (System V AMD64 ABI)

Key rules for integer/pointer arguments and return values:

- First six arguments: %rdi, %rsi, %rdx, %rcx, %r8, %r9
- Further arguments: pushed onto the stack (right-to-left)
- Return value: %rax (and %rdx for 128-bit results)
- Caller-saved (volatile) registers: %rax, %rcx, %rdx, %rsi, %rdi, %r8–%r11
- Callee-saved registers: %rbx, %rbp, %r12–%r15
- Stack must be 16-byte aligned before a `call`
- A 128-byte “red zone” below %rsp may be used by leaf functions without adjusting the stack pointer

Floating-point and vector arguments use the XMM/YMM registers under additional rules.

---

## 8. Undefined Behaviour and Compiler Optimisations

The C standard leaves many actions **undefined** (signed integer overflow, out-of-bounds array access, use of uninitialised variables, null-pointer dereference, \ldots).

When the compiler can prove that a program would encounter undefined behaviour on a given path, it is permitted to assume that path never occurs and to optimise accordingly. This can produce surprising results (deleted checks, unexpected control flow, etc.).

Safe low-level programming therefore requires both an understanding of the machine model and a disciplined avoidance of undefined behaviour.

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| Alignment         | Requirement that an object’s address be a multiple of a power of two |
| Padding           | Bytes inserted by the compiler to satisfy alignment |
| Stack frame       | Activation record of a function call |
| Frame pointer     | Register that points to a fixed location inside the current frame |
| Heap              | Dynamically allocated region managed by an allocator |
| ABI               | Rules for calling conventions, data layout, register usage |
| Undefined behaviour | Actions for which the C standard imposes no requirements |

---

## Formative Exercises

### Exercise 1
On a 64-bit Linux system, what is `sizeof(long)` and `sizeof(void *)`?

**Answer**  
Both are 8 bytes.

### Exercise 2
Why does a compiler often insert padding after a `char` field that is followed by an `int`?

**Answer**  
So that the `int` is aligned to a 4-byte boundary, which is required (or strongly preferred) by the architecture for efficient access.

### Exercise 3
In the System V AMD64 ABI, which register holds the first integer argument to a function?

**Answer**  
%rdi

### Exercise 4 (deeper)
A function needs to spill a callee-saved register. Where does it typically save it, and who is responsible for restoring it?

**Answer**  
It saves it inside its own stack frame (usually in the prologue) and restores it in the epilogue before returning. The callee is responsible for preserving the value.

### Exercise 5 (deeper)
Explain why the expression `i = i++ + 1;` is undefined behaviour in C and why a compiler may therefore produce unexpected code for it.

**Answer**  
The variable `i` is modified more than once between sequence points (or, in newer terminology, the side effects are unsequenced). The compiler is free to assume that such code never executes and may optimise the surrounding program in ways that appear to ignore the statement.

---

## Summary

- C data types have well-known sizes and alignments on a given platform; the compiler realises them with the underlying ISA types.
- Pointers are addresses; arrays and pointer arithmetic are scaled by the size of the pointed-to type.
- Structures may contain padding; stack frames organise local state; the heap provides dynamic storage.
- The ABI defines how functions exchange arguments and results and which registers must be preserved.
- Undefined behaviour gives the compiler broad licence; safe programs must avoid it.

---

## Next Lesson

**Lesson 5.4 — Debugging and Binary Analysis**  
We examine the practical tools and techniques used to inspect registers, memory, disassembly and program state, both for development and for understanding already-compiled binaries.

---

*End of Lesson 5.3*
