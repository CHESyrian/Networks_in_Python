# Lesson 5.4 — Debugging and Binary Analysis

**Module:** 5 – Low-Level Programming and Machine Code  
**Chapter:** 21  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate → Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain the role of debug symbols and the difference between source-level and instruction-level debugging.
2. Use breakpoints, single-stepping and register/memory inspection in a debugger.
3. Read the output of a disassembler and relate it to the original control flow.
4. Identify the principal ELF sections and program segments that are useful for analysis.
5. Distinguish static analysis from dynamic analysis and list common tools for each.
6. Appreciate the safety and ethical constraints that apply to binary analysis.

---

## Prerequisites

- Lessons 5.1–5.3
- Access to a Linux system with `gcc`, `gdb`, `objdump` (recommended for practice)

---

## 1. Debug Symbols

When a program is compiled with debugging information (e.g. `gcc -g`), the compiler and linker embed **debug symbols** (DWARF on Linux) that map:

- Machine addresses back to source file names and line numbers
- Register and stack locations back to variable names
- Type information for structures and classes

Without symbols a debugger can still operate at the instruction level, but the programmer must work with raw addresses and assembly. Stripping symbols (`strip`) removes this information, which is common for production binaries.

---

## 2. Source-Level and Instruction-Level Debugging

**Source-level debugging**  
The debugger presents the original source lines, lets you set breakpoints on line numbers, and displays variables by name.

**Instruction-level debugging**  
The debugger steps one machine instruction at a time, shows registers and raw memory, and is essential when:

- Optimisations have rearranged or eliminated code
- You are examining a binary that lacks symbols
- You are studying the precise behaviour of the machine

Both modes are usually available in the same tool (gdb, lldb).

---

## 3. Breakpoints and Single-Stepping

- A **breakpoint** replaces the instruction at a given address with a trap instruction (or uses hardware breakpoint registers). When execution reaches that address the processor raises an exception and the debugger gains control.
- **Single-stepping** (`stepi` / `nexti`) executes exactly one instruction and then returns control to the debugger.
- **Source-level stepping** (`step` / `next`) continues until the next source line is reached, which may comprise many machine instructions.

Conditional breakpoints and watchpoints (break when a variable changes) further increase power.

---

## 4. Inspecting Registers and Memory

Inside a debugger you can:

```
(gdb) info registers
(gdb) p/x $rax
(gdb) x/16gx $rsp          # examine 16 64-bit words at the stack pointer
(gdb) x/s 0x400678         # examine a C string
```

Understanding the calling convention and stack-frame layout lets you locate arguments, local variables and return addresses even without symbols.

---

## 5. Disassembly and Symbol Tables

```bash
objdump -d program          # disassemble executable sections
objdump -t program          # symbol table
objdump -h program          # section headers
readelf -a program          # rich ELF information
```

The disassembler shows the machine instructions, their addresses, and any symbols it can resolve. Relating the assembly back to the control-flow constructs of the original language is a core skill of binary analysis.

---

## 6. ELF Sections and Program Segments

Useful sections for analysis:

| Section     | Typical content                |
|-------------|--------------------------------|
| `.text`     | Executable code                |
| `.rodata`   | Read-only constants / strings  |
| `.data`     | Initialised global data        |
| `.bss`      | Zero-initialised global data   |
| `.symtab` / `.dynsym` | Symbol tables         |
| `.debug_*`  | DWARF debugging information    |

Program headers describe the **segments** that the loader maps into memory (read-only code segment, read-write data segment, etc.). The distinction between sections (linker view) and segments (loader view) is fundamental to ELF.

---

## 7. Static and Dynamic Analysis Fundamentals

**Static analysis** examines the binary without executing it:

- Disassembly and decompilation
- Control-flow and call-graph reconstruction
- Pattern matching for known functions or vulnerabilities
- Symbolic execution (advanced)

**Dynamic analysis** observes the program while it runs:

- Debugging and single-stepping
- Tracing system calls (`strace`) and library calls (`ltrace`)
- Recording execution traces or using instrumentation frameworks
- Fuzzing

Both approaches are complementary; many professional workflows combine them.

---

## 8. Safe Binary Analysis in Isolated Environments

Binary analysis, reverse engineering and vulnerability research must be performed:

- Only on binaries you are authorised to examine
- Inside isolated environments (virtual machines, containers, dedicated lab networks) when the binary is untrusted
- With awareness of legal and ethical constraints

The techniques themselves are neutral; their responsible use is part of professional practice.

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| Debug symbols     | Mapping from machine addresses to source locations and names |
| Breakpoint        | Location at which execution is deliberately stopped |
| Disassembly       | Translation of machine code back into assembly language |
| Static analysis   | Examination of a binary without executing it |
| Dynamic analysis  | Observation of a program while it runs |
| DWARF             | Dominant debugging-information format on Linux |
| Strip             | Removal of symbol and debug information from a binary |

---

## Formative Exercises

### Exercise 1
Why does compiling with `-g` make debugging far more convenient, and why are production binaries often stripped?

**Answer**  
`-g` embeds the mapping from addresses to source lines and variable names. Production binaries are stripped to reduce size and to make casual reverse engineering harder.

### Exercise 2
What is the difference between `step` and `stepi` in gdb?

**Answer**  
`step` advances to the next source line; `stepi` advances exactly one machine instruction.

### Exercise 3
Name two ELF sections that are especially useful when you are trying to understand the control flow of a stripped binary.

**Answer**  
`.text` (the code itself) and, if present, `.eh_frame` or other exception-handling information that can help reconstruct function boundaries. (Symbol tables are gone after stripping.)

### Exercise 4 (deeper)
A function has been inlined by the optimiser. What consequence does this have for source-level debugging, and how can you still examine the code?

**Answer**  
There is no longer a separate call site or a distinct frame for the inlined function; source-level “step into” may not behave as expected. You can still examine the generated instructions with instruction-level debugging or by reading the disassembly.

### Exercise 5 (deeper)
Why is it recommended to perform initial analysis of an untrusted binary inside a virtual machine or a container with limited privileges?

**Answer**  
The binary might be malware or contain exploits that target the analysis tools or the host operating system. Isolation limits the damage that can occur if the binary behaves maliciously when executed or even when merely parsed.

---

## Summary

- Debug symbols turn raw addresses into meaningful source locations; without them you work at the instruction level.
- Breakpoints, single-stepping and memory/register inspection are the basic interactive tools.
- Disassemblers and ELF utilities provide the static view of a binary.
- Static and dynamic techniques complement each other; both must be used responsibly and, when necessary, inside isolated environments.

---

## Checkpoint 5 — Low-Level Programming and Machine Code

Before moving on, make sure you can:

1. Trace a C program through the preprocessor → compiler → assembler → linker pipeline.  
2. Read simple x86-64 assembly and identify data movement, arithmetic and control flow.  
3. Map C variables, pointers, arrays and structs onto registers and memory.  
4. Explain the System V AMD64 calling convention at a working level.  
5. Use a debugger to set breakpoints, inspect registers and examine memory, and use `objdump`/`readelf` for static inspection.

---

## Next Module

**Module 6 — Operating Systems and Hardware Interaction**  
We examine how the operating system manages processes, memory, devices and the transition from power-on to a running user environment, and how user programs interact with the kernel through system calls.

---

*End of Lesson 5.4*
