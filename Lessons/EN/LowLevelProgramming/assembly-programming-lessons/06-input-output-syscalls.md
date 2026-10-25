# Lesson 6: Input, Output, and System Calls

## Learning objectives

- Issue `write`, `read`, and `exit` system calls with the correct registers
- Interpret the value returned in `rax` after a syscall
- Reserve a buffer in `.bss` and use it for input
- Build a simple echo program and a prompted read program
- Convert a single ASCII digit to its numeric value

## Writing to standard output

```text
rax = 1       sys_write
rdi = fd      1 = stdout, 2 = stderr
rsi = buffer  address of bytes
rdx = count   number of bytes
```

On success `rax` holds the number of bytes written. A negative value is an error (`-errno`).

## Reading from standard input

```asm
section .bss
    buffer resb 64

section .text
    mov rax, 0          ; sys_read
    mov rdi, 0          ; stdin
    mov rsi, buffer
    mov rdx, 64
    syscall
    ; rax = bytes read (0 = EOF, <0 = error)
```

`.bss` reserves zero-filled storage that does not bloat the on-disk executable.

## Echo program

```asm
global _start

section .bss
    buffer resb 64

section .text
_start:
    mov rax, 0
    mov rdi, 0
    mov rsi, buffer
    mov rdx, 64
    syscall
    test rax, rax
    jle .exit           ; EOF or error

    mov rdx, rax        ; byte count for write
    mov rax, 1
    mov rdi, 1
    mov rsi, buffer
    syscall

.exit:
    mov rax, 60
    xor rdi, rdi
    syscall
```

This echoes at most 64 bytes. It does not parse numbers or handle every I/O edge case.

## Prompted input pattern

```asm
section .data
    prompt db "Enter text: "
    prompt_len equ $ - prompt

section .bss
    buffer resb 128

; write prompt, then read
    mov rax, 1
    mov rdi, 1
    mov rsi, prompt
    mov rdx, prompt_len
    syscall

    mov rax, 0
    mov rdi, 0
    mov rsi, buffer
    mov rdx, 128
    syscall
```

## ASCII digits

Characters `'0'`…`'9'` have consecutive code points. Subtract `'0'` (0x30) to obtain the numeric value:

```asm
mov al, [buffer]
sub al, '0'         ; al is now 0–9 if input was a digit
```

Validate the range before using the result in arithmetic.

## Practice

1. Add a prompt before reading input.
2. Write only the first half of the bytes that were read.
3. Detect end-of-file when `read` returns zero and exit cleanly.
4. Convert a single ASCII digit to a number and exit with that status.
5. Read a line and print it twice.

## Review questions

1. Which registers hold the arguments to `sys_write`?
2. What does a negative value in `rax` after a syscall mean?
3. Why is a buffer for `read` usually placed in `.bss`?
4. How do you turn the character `'7'` into the integer 7?

## Key idea

A system call is a contract with the kernel: exact registers, defined return values, and no automatic safety. Input arrives as raw bytes until you interpret them.
