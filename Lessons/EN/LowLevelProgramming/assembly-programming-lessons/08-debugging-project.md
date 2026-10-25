# Lesson 8: Debugging and Final Project

## Learning objectives

- Build with DWARF debug information and use GDB for single-stepping
- Inspect registers and memory
- Recognize the most common beginner assembly bugs
- Complete a small end-to-end project that reads text, converts a number, and reports properties

## Build with debug information

```bash
nasm -felf64 -g -F dwarf program.asm -o program.o
ld program.o -o program
gdb ./program
```

### Essential GDB commands

| Command | Purpose |
|---------|---------|
| `break _start` | Set a breakpoint at the entry point |
| `run` | Start the program |
| `si` / `ni` | Step one instruction (into / over calls) |
| `continue` | Resume until next breakpoint |
| `info registers` | Show general-purpose registers |
| `p $rax` | Print a single register |
| `x/16xb buffer` | Examine 16 bytes in hex |
| `x/s message` | Examine a C-style string |
| `x/10gd table` | Examine 10 giant (8-byte) decimals |
| `bt` | Backtrace |
| `quit` | Exit |

Set a breakpoint, run, then single-step while watching registers change. This is the fastest way to learn what each instruction actually does.

## Common beginner errors

- `mov rax, label` when you needed `mov rax, [label]`
- Wrong register for a syscall argument
- Reading or writing past the end of a buffer
- Forgetting that `syscall` clobbers `rcx` and `r11`
- Destroying a callee-saved register without restoring it
- Unbalanced stack before `ret`
- Signed jump used on unsigned data (or the reverse)
- Treating arbitrary input bytes as a null-terminated string
- Off-by-one in length calculations (`equ $ - label` is correct; manual counts often are not)

## Final project: number analyzer

Create a standalone NASM/Linux program that:

1. Prints a prompt (e.g. `Enter a number: `).
2. Reads a line containing up to 32 ASCII decimal digits (ignore a trailing newline).
3. Converts the text to an unsigned 64-bit integer (handle overflow simply: clamp or report error).
4. Prints the number in decimal and in hexadecimal.
5. Reports whether the number is even or odd.
6. Exits with status 0 on success, non-zero on invalid input.

### Suggested structure

```text
_start
  → print_prompt
  → read_line
  → parse_uint
  → print_decimal
  → print_hex
  → print_parity
  → exit
```

You may implement printing helpers by building a digit buffer on the stack or in `.bss` and then calling `sys_write`.

### Design notes

- Validate that every character is `'0'`–`'9'` before converting.
- Empty input and overflow are error cases.
- Keep each concern in its own labeled procedure.
- Test with `0`, `1`, `42`, a large number, and invalid strings such as `12a3`.

### Extension ideas

- Accept an optional leading `+`
- Support a simple signed input
- Print the number of set bits (population count)
- Compare the number against a constant threshold

## Beginner course checklist

- [ ] Assemble and link a program with NASM and `ld`
- [ ] Use `sys_write`, `sys_read`, and `sys_exit`
- [ ] Move data between registers and memory with correct sizes
- [ ] Write loops and simple procedures with `call` / `ret`
- [ ] Follow the basic System V argument registers
- [ ] Inspect a running program with GDB
- [ ] Completed the number-analyzer project

## Key ideas

Debuggers turn mystery into observation. Build small, test often, and keep register usage and buffer bounds explicit. The project ties together every idea from the beginner track.
