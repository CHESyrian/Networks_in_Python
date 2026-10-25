# Lesson 5.2 — Assembly Language Fundamentals

**Module:** 5 – Low-Level Programming and Machine Code  
**Chapter:** 19  
**Estimated Time:** 180–210 minutes  
**Level:** Intermediate → Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Identify the principal registers of a typical modern ISA (focus on x86-64 and a brief look at ARM64).
2. Read and write simple data-movement, arithmetic, logical and control-flow instructions.
3. Understand how labels, jumps and conditional branches implement control flow.
4. Explain the basic stack operations (push, pop) and their relationship to procedure calls.
5. Recognise common assembly directives and the overall layout of an assembly source file.
6. Follow a short fragment of compiler-generated assembly and map it back to the original C.

---

## Prerequisites

- Lesson 5.1
- Understanding of the ISA concepts from Module 3

---

## 1. Registers and Register Naming

### x86-64 (System V AMD64 ABI)

16 general-purpose 64-bit registers:

| Register | Common name / use                  | 32-bit view | 8-bit view (low) |
|----------|------------------------------------|-------------|------------------|
| %rax     | Return value, caller-saved         | %eax        | %al              |
| %rbx     | Callee-saved                       | %ebx        | %bl              |
| %rcx     | 4th argument, caller-saved         | %ecx        | %cl              |
| %rdx     | 3rd argument, caller-saved         | %edx        | %dl              |
| %rsi     | 2nd argument, caller-saved         | %esi        | %sil             |
| %rdi     | 1st argument, caller-saved         | %edi        | %dil             |
| %rbp     | Frame pointer (callee-saved)       | %ebp        |                  |
| %rsp     | Stack pointer                      | %esp        |                  |
| %r8–%r9  | 5th & 6th arguments                |             |                  |
| %r10–%r11| Caller-saved temporaries           |             |                  |
| %r12–%r15| Callee-saved                       |             |                  |

(The exact calling-convention roles are defined by the ABI.)

### ARM64 (AArch64) — brief contrast

- 31 general-purpose 64-bit registers X0–X30
- X0–X7 used for arguments and return value
- X29 = frame pointer, X30 = link register (return address)
- Dedicated stack pointer SP and zero register XZR/WZR

---

## 2. Data Movement Instructions

**x86-64 examples (AT&T syntax)**

```asm
movq  %rax, %rbx        # rbx ← rax
movq  $42,  %rax        # rax ← immediate 42
movq  (%rsi), %rax      # rax ← memory[rsi]   (load)
movq  %rax, (%rdi)      # memory[rdi] ← rax   (store)
leaq  8(%rbp), %rax     # rax ← rbp+8         (address calculation)
```

Size suffixes: `q` = 64-bit, `l` = 32-bit, `w` = 16-bit, `b` = 8-bit.

---

## 3. Arithmetic and Logical Instructions

```asm
addq  %rbx, %rax        # rax ← rax + rbx
subq  $1,   %rax        # rax ← rax - 1
imulq %rbx, %rax        # rax ← rax * rbx
andq  %rbx, %rax
orq   %rbx, %rax
xorq  %rax, %rax        # common idiom to zero a register
shlq  $3,   %rax        # rax ← rax << 3
sarq  $1,   %rax        # arithmetic shift right
```

Many instructions can take one operand from memory, but the RISC-like preference of compilers is to keep values in registers.

---

## 4. Comparisons and Conditional Jumps

```asm
cmpq  %rbx, %rax        # set flags as for (rax - rbx)
testq %rax, %rax        # set flags as for (rax & rax)

je    label             # jump if equal (ZF=1)
jne   label             # jump if not equal
jg    label             # jump if greater (signed)
jl    label
ja    label             # jump if above (unsigned)
jmp   label             # unconditional jump
```

Flags (condition codes) are set by arithmetic and comparison instructions and are tested by the conditional jumps.

---

## 5. Labels and Branches

A **label** is a symbolic name for an address:

```asm
loop_start:
    \ldots
    decq  %rcx
    jne   loop_start
```

Compilers and assemblers turn labels into relative or absolute offsets in the machine code.

---

## 6. Stack Operations

The stack grows **downward** (toward lower addresses).

```asm
pushq %rax              # rsp ← rsp-8;  mem[rsp] ← rax
popq  %rbx              # rbx ← mem[rsp]; rsp ← rsp+8
```

The stack is used for:

- Saving return addresses
- Saving callee-saved registers
- Allocating local variables (by adjusting %rsp)
- Passing arguments that do not fit in registers

![Typical stack frame](../diagrams/20-stack-frame.png)

---

## 7. Procedures and Function Calls

Typical call sequence (x86-64 System V):

1. Place arguments in %rdi, %rsi, %rdx, %rcx, %r8, %r9 (and stack if more)
2. `call  target` — pushes return address and jumps
3. Callee may save callee-saved registers and set up a frame pointer
4. Callee executes the body
5. Return value placed in %rax
6. `ret` — pops return address into %rip

The exact rules (which registers are caller-saved vs callee-saved, stack alignment, red zone, \ldots) are defined by the **ABI**.

---

## 8. Assembly Directives

Directives are instructions to the assembler, not machine instructions:

```asm
.globl  main            # export the symbol
.text                   # subsequent bytes belong to code section
.data                   # subsequent bytes belong to data section
.quad   42              # emit an 8-byte constant
.asciz  "hello"         # emit a null-terminated string
.align  16              # align the next address
```

---

## 9. Reading Disassembled Code

Useful tools:

- `objdump -d` — disassemble executable sections
- `gdb` / `lldb` — interactive disassembly and single-stepping
- Compiler explorer (godbolt.org) — see the assembly generated for a C/C++ fragment

When reading compiler output, look first for:

- The function prologue (stack-frame setup)
- The mapping of variables to registers or stack slots
- The condition codes and branches that implement `if`/`while`/`for`
- The epilogue and `ret`

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| AT&T vs Intel syntax | Two common notations for x86 assembly |
| Caller-saved      | Register the caller must save if it needs the value after a call |
| Callee-saved      | Register the callee must preserve |
| Condition codes   | Flags set by arithmetic/compare and tested by branches |
| Prologue / Epilogue | Code that sets up and tears down a stack frame |
| ABI               | Application Binary Interface — calling convention and more |

---

## Formative Exercises

### Exercise 1
What is the effect of the instruction `xorq %rax, %rax`?

**Answer**  
It sets %rax to zero (and is often preferred by compilers because it is a short, dependency-breaking idiom).

### Exercise 2
Write the x86-64 assembly for a simple infinite loop that increments %rax on every iteration.

**Answer**
```asm
loop:
    incq  %rax
    jmp   loop
```

### Exercise 3
Why does a `call` instruction need to push a return address onto the stack?

**Answer**  
So that the corresponding `ret` can later transfer control back to the instruction that follows the call.

### Exercise 4 (deeper)
In the System V AMD64 ABI the first six integer/pointer arguments are passed in registers. What happens when a function has a seventh argument?

**Answer**  
It is placed on the stack (at a known positive offset from the stack pointer or frame pointer at the call site).

### Exercise 5 (deeper)
Compilers often prefer `testq %rax,%rax` followed by `jz` instead of `cmpq $0,%rax`. Why?

**Answer**  
`test` with the same register does not need an immediate operand, produces a shorter encoding, and is sufficient to set the zero flag.

---

## Summary

- Assembly language makes the registers, flags and memory operations of the ISA visible.
- Data-movement, arithmetic, logical and control-flow instructions are the basic vocabulary.
- The stack and the calling convention implement procedures.
- Reading compiler-generated assembly is an essential skill for understanding performance and for low-level debugging.

---

## Next Lesson

**Lesson 5.3 — C and the Machine-Level Model**  
We examine how C data types, pointers, arrays, structs, stack frames and the heap are realised by the compiler, and we look at the System V AMD64 ABI in more detail.

---

*End of Lesson 5.2*
