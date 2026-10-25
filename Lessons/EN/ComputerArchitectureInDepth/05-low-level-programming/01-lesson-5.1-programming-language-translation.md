# Lesson 5.1 — Programming Language Translation

**Module:** 5 – Low-Level Programming and Machine Code  
**Chapter:** 18  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Distinguish high-level languages, assembly languages and machine code.
2. Describe the roles of the preprocessor, compiler, assembler and linker.
3. Explain the difference between static and dynamic linking.
4. Outline the structure of an object file and of an executable (ELF).
5. Trace a simple C program from source text to a runnable binary.

---

## Prerequisites

- Modules 1–4 completed
- Familiarity with at least one high-level language (preferably C or C-like)

---

## 1. High-Level Languages and Low-Level Languages

**High-level languages** (C, C++, Rust, Go, Python, \ldots) express algorithms in terms of variables, control structures, functions and abstract data types. They hide the details of registers, memory addresses and instruction encodings.

**Assembly language** is a human-readable form of the machine’s instruction set. Each assembly statement usually corresponds to one machine instruction (or a small number of them).

**Machine code** is the binary encoding that the processor actually fetches and executes.

The translation from high-level source to machine code is performed by a series of tools that together form the **toolchain**.

---

## 2. Compilers, Interpreters and Assemblers

| Tool          | Input                  | Output                     | Typical use |
|---------------|------------------------|----------------------------|-------------|
| Preprocessor  | Source with directives | Pure source text           | C/C++ `#include`, `#define` |
| Compiler      | High-level source      | Assembly or object code    | `gcc -S`, `clang` |
| Assembler     | Assembly text          | Object file (.o)           | `as`, `gas` |
| Linker        | Object files + libraries | Executable or shared library | `ld`, `gold`, `lld` |
| Interpreter   | Source or bytecode     | Direct execution           | Python, JVM, etc. |

A pure interpreter never produces a standalone machine-code file; a compiler does.

---

## 3. The Compilation Pipeline

![From source to executable](../diagrams/19-compilation-pipeline.png)

### Preprocessing
- Expands `#include` files
- Performs macro substitution
- Conditionally compiles code (`#ifdef`)

### Compilation proper
- Lexical analysis, parsing, semantic analysis
- Intermediate representation (IR)
- Optimisations
- Code generation → assembly text (or directly to object code)

### Assembly
- Translates mnemonic instructions and directives into binary machine code and relocation records
- Produces an **object file**

### Linking
- Combines multiple object files and libraries
- Resolves external symbols
- Assigns final addresses
- Produces an **executable** or a shared library

---

## 4. Object Files and Executable Files

An **object file** contains:

- Machine code for the functions defined in the translation unit
- Data for global and static variables
- Symbol table (defined and undefined symbols)
- Relocation entries that tell the linker how to patch addresses
- Debugging information (optional)

An **executable** is a fully linked binary that the operating system can load into memory and run. On Linux and most Unix-like systems the dominant format is **ELF** (Executable and Linkable Format).

---

## 5. Linking and Loading

**Static linking** copies the required library code into the executable at link time. The resulting binary is self-contained but large, and library updates require re-linking.

**Dynamic linking** records references to shared libraries. At load time (or on first use) the dynamic linker/loader maps the shared libraries into the process address space and resolves the symbols. This saves disk space and memory, and allows libraries to be updated without rebuilding every program.

The operating system’s **loader**:

1. Reads the executable’s program headers
2. Maps the loadable segments into the virtual address space
3. Performs any necessary relocations
4. Transfers control to the entry point (usually `_start`, which later calls `main`)

---

## 6. Static vs Dynamic Linking — Trade-offs

| Aspect              | Static                         | Dynamic                          |
|---------------------|--------------------------------|----------------------------------|
| Binary size         | Larger                         | Smaller                          |
| Memory use          | Each process has its own copy  | Shared pages among processes     |
| Startup time        | Usually faster                 | Extra work by dynamic linker     |
| Library updates     | Requires rebuild               | Transparent (with care)          |
| Deployment          | Single file                    | Must ship or rely on system libs |

Modern systems use dynamic linking for almost all ordinary applications; static linking is still common for small embedded binaries, rescue tools and some security-sensitive programs.

---

## 7. The ELF Executable Format (overview)

ELF files contain:

- An **ELF header** describing the file
- **Program headers** that tell the loader which segments to map
- **Section headers** used by the linker and by debugging tools
- Sections such as `.text` (code), `.rodata` (constants), `.data` (initialised data), `.bss` (zero-initialised data), symbol tables, relocation tables, etc.

![ELF sections to segments](../diagrams/21-elf-sections.png)

At run time the loader cares mainly about the program headers (segments); the section headers remain useful for debuggers and binary-analysis tools.

---

## Key Terms

| Term            | Definition |
|-----------------|------------|
| Preprocessor    | Textual transformation stage before compilation |
| Compiler        | Translates high-level source into assembly or object code |
| Assembler       | Translates assembly into machine code (object file) |
| Linker          | Combines object files and libraries into an executable |
| Object file     | Relocatable machine code + symbols + relocations |
| Static linking  | Library code copied into the executable at link time |
| Dynamic linking | Library code mapped at load / run time |
| ELF             | Standard executable and object format on Linux |

---

## Formative Exercises

### Exercise 1
What is the principal difference between an object file and an executable file?

**Answer**  
An object file still contains unresolved external symbols and relocation records; an executable has all symbols resolved and is ready to be mapped into memory by the loader.

### Exercise 2
Why does a C compiler typically invoke the preprocessor, compiler proper, assembler and linker even when you type a single command such as `gcc hello.c`?

**Answer**  
Because the transformation from source text to a runnable binary consists of several distinct stages; the driver program (`gcc`) orchestrates them for convenience.

### Exercise 3
Give one advantage and one disadvantage of dynamic linking compared with static linking.

**Answer**  
Advantage: smaller binaries and shared library pages in memory; easier library updates.  
Disadvantage: dependency on external libraries at run time; slightly higher startup cost.

### Exercise 4 (deeper)
When a program calls `printf`, how does the dynamic linker arrange that the call actually reaches the code inside `libc`?

**Answer**  
At load time (or on first call via lazy binding) the dynamic linker looks up the symbol `printf` in the already-mapped `libc` and writes the final address into the Global Offset Table (GOT) / Procedure Linkage Table (PLT) entry used by the call site.

### Exercise 5 (deeper)
Why do compilers emit relocation entries instead of final addresses in object files?

**Answer**  
Because the ultimate memory addresses of code and data are not known until the linker has combined all object files and assigned final load addresses. Relocations tell the linker (or the dynamic loader) how to patch the correct addresses later.

---

## Summary

- High-level source is transformed by a pipeline of tools into machine code.
- Object files are relocatable building blocks; the linker resolves symbols and produces an executable.
- Static linking embeds library code; dynamic linking defers binding until load or run time.
- ELF is the dominant binary format on Linux; it cleanly separates linking information (sections) from loading information (segments).

---

## Next Lesson

**Lesson 5.2 — Assembly Language Fundamentals**  
We examine the registers, instruction categories, control-flow constructs and calling conventions that appear when you look at the assembly generated from a C program.

---

*End of Lesson 5.1*
