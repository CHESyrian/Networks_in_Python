# Lesson 1: Your First Assembly Program

## Learning objectives

- Write, assemble, link, and run a minimal x86-64 Linux program with NASM
- Identify the roles of `.data` and `.text` sections
- Use Linux system calls `write` and `exit` via the `syscall` instruction
- Understand labels, `equ`, and basic comments

## Prerequisites and tools

```bash
nasm -v
ld --version
```

This course targets **x86-64 Linux with NASM syntax**. Examples are not portable to ARM, macOS (different ABI), Windows, or other assemblers without changes.

## Source code

Create `hello.asm`:

```asm
global _start

section .data
    message db "Hello, Assembly!", 10
    message_length equ $ - message

section .text
_start:
    mov rax, 1                  ; sys_write
    mov rdi, 1                  ; fd = stdout
    mov rsi, message            ; buffer address
    mov rdx, message_length     ; byte count
    syscall

    mov rax, 60                 ; sys_exit
    xor rdi, rdi                ; status = 0
    syscall
```

Build and run:

```bash
nasm -felf64 hello.asm -o hello.o
ld hello.o -o hello
./hello
```

## What the program contains

| Piece | Meaning |
|-------|---------|
| `global _start` | Makes the entry symbol visible to the linker |
| `section .data` | Initialized data (the message bytes) |
| `section .text` | Executable instructions |
| `_start` | Entry point used by the linker for standalone programs |
| `db` | Define byte(s) |
| `equ` | Assemble-time constant |
| `$` | Current location counter |
| `;` | Comment to end of line |

`message_length equ $ - message` computes the length of the message at assembly time.

## The `syscall` instruction

On Linux x86-64 the kernel is invoked with `syscall`. Convention for the first few arguments:

| Register | Role |
|----------|------|
| `rax` | System-call number |
| `rdi` | 1st argument |
| `rsi` | 2nd argument |
| `rdx` | 3rd argument |
| `r10` | 4th argument (note: not `rcx`) |
| `r8` | 5th |
| `r9` | 6th |

Common calls used in this course:

- `1` — `write(fd, buf, count)`
- `0` — `read(fd, buf, count)`
- `60` — `exit(status)`

Return values appear in `rax` (negative values indicate errors encoded as `-errno`).

## Practice

1. Change the message and rebuild.
2. Print two lines by defining two messages and issuing two `write` calls.
3. Change the exit status to `7` and inspect it with `echo $?`.
4. Add a comment before every register setup explaining its purpose.
5. Replace `xor rdi, rdi` with `mov rdi, 0` and confirm the program still works. Prefer `xor` for zeroing — it is shorter and a common idiom.

## Review questions

1. Why is `_start` declared `global`?
2. What does `equ $ - message` compute?
3. Which register holds the system-call number?
4. What happens if you omit the final `sys_exit`?

## Key idea

Assembly is a sequence of explicit operations. The processor does not infer intent: every value must be placed in the correct register or memory location before an instruction uses it.
