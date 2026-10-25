# Lesson 2: Registers, Numbers, and Data

## Learning objectives

- Name the main general-purpose registers and their sub-registers
- Move immediate values and register-to-register values with `mov`
- Write numbers in decimal, hexadecimal, and binary
- Define initialized data with `db`, `dw`, `dd`, `dq`
- Understand that writing a 32-bit register clears the upper 32 bits of the 64-bit register

## General-purpose registers

The primary 64-bit general-purpose registers on x86-64 are:

`rax`, `rbx`, `rcx`, `rdx`, `rsi`, `rdi`, `rbp`, `rsp`, `r8`–`r15`

Many instructions give some of them special roles (e.g. `rsp` is the stack pointer, `rax` often holds return values), but most can hold ordinary integer or pointer values.

### Size views of one register

```text
rax   64 bits
 eax  32 low bits
  ax  16 low bits
  ah  high 8 of ax
  al  low  8 of ax
```

**Important rule:** writing to a 32-bit register (`eax`, `ebx`, …) zero-extends into the full 64-bit register. Writing to 16-bit or 8-bit parts does **not** clear the upper bits.

```asm
mov rax, 0xFFFFFFFFFFFFFFFF
mov eax, 1          ; rax is now 0x0000000000000001
```

## Moving values

```asm
mov rax, 42         ; immediate → register
mov rbx, rax        ; register → register
mov ecx, 7          ; 32-bit write; upper rcx bits become 0
```

`mov` copies. It does not destroy the source or create any lasting link between registers.

There is no single instruction that moves an arbitrary 64-bit immediate into every register in all situations; for large constants you may need `mov rax, imm64` (which NASM supports) or load from memory.

## Number bases

```asm
mov rax, 25         ; decimal
mov rbx, 0x19       ; hexadecimal
mov rcx, 11001b     ; binary
mov rdx, 0o31       ; octal (less common)
```

Hexadecimal is the usual choice when reading addresses, masks, and raw memory dumps.

## Defining data

```asm
section .data
    byte_val   db 0x41          ; 1 byte
    word_val   dw 1000          ; 2 bytes
    dword_val  dd 100000        ; 4 bytes
    qword_val  dq 1             ; 8 bytes
    message    db "Hi", 10, 0   ; bytes + newline + null
    times_10   times 10 db 0    ; 10 zero bytes
```

| Directive | Size |
|-----------|------|
| `db` | 1 byte |
| `dw` | 2 bytes |
| `dd` | 4 bytes |
| `dq` | 8 bytes |

Uninitialized space belongs in `.bss` with `resb`, `resw`, `resd`, `resq` (next lessons).

## Practice

1. Load several constants into different registers using decimal and hex forms; exit with status equal to one of them.
2. Define a message and its length with `equ $ - label`. Print it.
3. Write a program that places `0xDEADBEEF` into `eax` and then inspects the full `rax` in a debugger (or prints it via a small helper later).
4. Create a table of five `dq` values and note their addresses with labels.

## Review questions

1. After `mov rax, -1` followed by `mov eax, 5`, what is the value of `rax`?
2. Why is hexadecimal convenient for addresses?
3. What is the difference between `db` and `dq`?
4. Does `mov rbx, rax` leave `rax` unchanged?

## Key ideas

Registers are fast storage with fixed names and sizes. Know which width you are writing, and remember that a 32-bit write zeros the upper half of the 64-bit register.
