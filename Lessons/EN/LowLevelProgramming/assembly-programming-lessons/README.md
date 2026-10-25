# Beginner Assembly Programming Course

This course teaches **x86-64 Assembly on Linux using NASM syntax**. Assembly is processor-specific, so the examples are not directly portable to ARM, macOS, Windows, or other assemblers.

## Required tools

Install or verify NASM and the GNU linker:

```bash
nasm -v
ld --version
```

Compile and link a standalone program:

```bash
nasm -felf64 program.asm -o program.o
ld program.o -o program
./program
```

The examples use Linux system calls directly and do not depend on C libraries.

## Lessons

1. [Your First Assembly Program](01-first-program.md)
2. [Registers, Numbers, and Data](02-registers-and-data.md)
3. [Memory and Addressing Modes](03-memory-and-addressing.md)
4. [Arithmetic, Flags, and Branches](04-arithmetic-and-branches.md)
5. [Loops, Procedures, and the Stack](05-loops-procedures-stack.md)
6. [Input, Output, and System Calls](06-input-output-syscalls.md)
7. [Arrays and Strings](07-arrays-and-strings.md)
8. [Debugging and Final Project](08-debugging-project.md)

## Learning advice

Type each example instead of only copying it. Assemble with warnings where possible, inspect register values in a debugger, and keep a table of what every instruction changes. Assembly rewards precision: register sizes, memory addresses, flags, and calling conventions all matter.
