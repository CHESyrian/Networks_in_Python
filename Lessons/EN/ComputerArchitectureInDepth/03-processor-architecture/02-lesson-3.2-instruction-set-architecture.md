# Lesson 3.2 — Instruction Set Architecture (ISA)

**Module:** 3 – Computer Organization and Processor Architecture  
**Chapter:** 10  
**Estimated Time:** 180–210 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Define Instruction Set Architecture and explain its role as the contract between hardware and software.
2. Identify the main fields of a machine instruction (opcode, operands, addressing information).
3. Classify common instruction formats and addressing modes.
4. Distinguish the major categories of instructions (data transfer, arithmetic/logical, control flow).
5. Explain the essential differences between CISC and RISC design philosophies.
6. Give a high-level overview of two contemporary ISAs: x86-64 and ARM64 (AArch64).

---

## Prerequisites

- Lesson 3.1 (Computer Organization)
- Understanding of registers, memory and binary encoding

---

## 1. What Is an Instruction Set Architecture?

The **Instruction Set Architecture (ISA)** is the precise interface that software sees when it talks to a processor. It specifies:

- The set of instructions the processor can execute
- The registers that are architecturally visible
- The data types and sizes that are supported
- The memory model and addressing modes
- The encoding of instructions into binary
- The behaviour of exceptions and interrupts
- The rules for privilege levels and protection

Everything below the ISA (pipeline organisation, cache sizes, number of execution units, branch predictor, etc.) is **microarchitecture** and can change from one implementation to another without breaking software.

The ISA is therefore the long-term binary compatibility contract.

---

## 2. Machine Instructions and Opcodes

Every machine instruction is a binary word (or a sequence of bytes) that contains at least:

- An **opcode** — the field that tells the processor *what* operation to perform
- Zero or more **operand specifiers** — registers, memory addresses, or immediate constants

Example (conceptual 32-bit instruction):

```
31          24 23          16 15           8 7            0
┌─────────────┬──────────────┬──────────────┬──────────────┐
│   opcode    │   reg dest   │   reg src1   │   reg src2   │
└─────────────┴──────────────┴──────────────┴──────────────┘
```

Real ISAs use many different formats; some are fixed-length (typical of RISC), others variable-length (typical of x86).

---

## 3. Instruction Formats

Common organisational patterns:

| Style              | Characteristics                          | Examples          |
|--------------------|------------------------------------------|-------------------|
| Fixed-length       | Every instruction occupies the same number of bytes | ARM64, RISC-V, MIPS |
| Variable-length    | Instruction length depends on opcode and operands | x86 / x86-64     |
| Register-register  | Operands come from registers; memory accessed only by load/store | Classic RISC     |
| Register-memory    | One operand may be in memory             | Classic CISC (x86) |

A fixed-length, register-register design simplifies decoding and pipelining; a variable-length, register-memory design can produce denser code.

---

## 4. Operands and Addressing Modes

An **addressing mode** describes how the processor calculates the effective address of an operand.

Common modes:

| Mode              | Effective address calculation          | Typical use                  |
|-------------------|----------------------------------------|------------------------------|
| Immediate         | The operand is a constant in the instruction | Loading small constants     |
| Register          | Operand is in a register               | Fast arithmetic              |
| Base + Offset     | Reg + signed constant                  | Accessing local variables, struct fields |
| Base + Index      | Reg1 + Reg2                            | Array access                 |
| Base + Index + Offset | Reg1 + Reg2 + const                | More flexible array/struct   |
| PC-relative       | PC + signed offset                     | Branches and position-independent code |

RISC ISAs usually support a modest set of simple modes; CISC ISAs historically offered a rich collection of complex modes.

---

## 5. Categories of Instructions

### Data Transfer
- Move data between registers
- Load from memory into a register
- Store from a register into memory
- Move immediate constants

### Arithmetic and Logical
- Integer add, subtract, multiply, divide
- Bitwise AND, OR, XOR, NOT
- Shifts and rotates
- Comparison instructions that set flags

### Control Flow
- Unconditional jumps / branches
- Conditional branches (based on flags or register values)
- Procedure call and return
- System calls / traps

### Other
- Floating-point and SIMD/vector instructions
- Atomic memory operations
- Privilege and system-control instructions

---

## 6. Load/Store Architectures

Most modern RISC designs are **load/store architectures**:

- Arithmetic and logical instructions operate only on registers.
- The only instructions that access memory are explicit loads and stores.

This separation:

- Simplifies the data path and the pipeline
- Makes it easier to schedule memory operations
- Encourages the compiler to keep frequently used values in registers

x86, by contrast, allows many arithmetic instructions to take one operand from memory (a classic CISC feature).

---

## 7. CISC and RISC

**CISC — Complex Instruction Set Computer**

- Rich, powerful instructions that may perform several operations
- Variable-length encodings
- Many addressing modes
- Historically motivated by scarce memory and limited compiler technology
- Classic example: x86

**RISC — Reduced Instruction Set Computer**

- Simple, regular instructions that typically perform one operation
- Fixed-length encodings
- Load/store architecture
- Large general-purpose register files
- Designed for efficient pipelining and compiler code generation
- Classic examples: MIPS, SPARC, ARM, RISC-V

Modern reality is more nuanced: today’s x86 processors translate complex CISC instructions into internal RISC-like micro-operations, while many RISC processors have acquired more complex features (predication, sophisticated addressing, SIMD, etc.). The philosophical distinction remains useful for understanding design trade-offs.

---

## 8. Contemporary ISA Overviews

### x86-64 (AMD64 / Intel 64)

- Variable-length instructions (1–15 bytes)
- 16 general-purpose 64-bit registers (RAX, RBX, \ldots, R15)
- Complex addressing modes
- Rich legacy support (still executes 16-bit and 32-bit code)
- Dominant in desktop, laptop and server markets

### ARM64 (AArch64)

- Fixed-length 32-bit instructions
- 31 general-purpose 64-bit registers (X0–X30) plus a zero register and stack pointer
- Load/store architecture
- Designed for energy efficiency and clean 64-bit operation
- Dominant in mobile devices, increasingly important in servers and laptops

Both ISAs continue to evolve with extensions for security, cryptography, machine learning and vector processing.

---

## Key Terms

| Term                 | Definition |
|----------------------|------------|
| ISA                  | The programmer-visible interface of a processor |
| Opcode               | Field that identifies the operation |
| Addressing mode      | Rule for calculating the effective address of an operand |
| Load/store architecture | Only load and store instructions access memory |
| CISC                 | Complex Instruction Set Computer |
| RISC                 | Reduced Instruction Set Computer |
| Microarchitecture    | The internal implementation of an ISA |

---

## Formative Exercises

### Exercise 1
Why can two processors that implement exactly the same ISA have very different performance?

**Answer**  
Performance depends on microarchitecture (pipeline depth, cache sizes, number of execution units, branch prediction, clock frequency, etc.), which is free to vary as long as the ISA contract is respected.

### Exercise 2
A RISC instruction set has fixed 32-bit instructions and 32 registers. Roughly how many bits are typically needed for the opcode if each instruction can specify three registers?

**Answer**  
Three register fields × 5 bits = 15 bits. That leaves roughly 17 bits for the opcode and any immediate or function fields (exact allocation varies by ISA).

### Exercise 3
Explain one advantage and one disadvantage of variable-length instructions.

**Answer**  
Advantage: denser code (common operations can be encoded in fewer bytes).  
Disadvantage: more complex decoding, harder to pipeline, potential for instruction-cache fragmentation.

### Exercise 4 (deeper)
Why do load/store architectures tend to have larger register files than classic CISC architectures?

**Answer**  
Because every value that will be used in arithmetic must first be brought into a register, the compiler needs many registers to keep intermediate results and frequently used variables without constantly spilling to memory.

### Exercise 5 (deeper)
Modern x86 processors decode complex instructions into internal micro-operations (µops). In what sense has the x86 ISA become a “compatibility layer” rather than a direct description of the hardware?

**Answer**  
The programmer still writes (or the compiler still emits) x86 instructions, but the hardware no longer executes those instructions directly. An internal translation layer converts them into a simpler, RISC-like stream that the execution engine understands. The public ISA is therefore an abstraction maintained for software compatibility.

---

## Summary

- The ISA is the binary interface between software and hardware.
- Instructions consist of an opcode and operand specifiers; addressing modes determine how operand locations are calculated.
- RISC designs favour simplicity, fixed length and load/store architecture; CISC designs favour dense, powerful instructions.
- Contemporary processors often blend ideas from both traditions while preserving a stable ISA for software.

---

## Next Lesson

**Lesson 3.3 — The Instruction Execution Cycle**  
We follow a single instruction through the classic stages: fetch, decode, execute, memory access and write-back, and see how the Program Counter is updated.

---

*End of Lesson 3.2*
