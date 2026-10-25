# Lesson 3: Memory and Addressing Modes

## Learning objectives

- Load from and store to memory with `[label]` and sized operands
- Use the general addressing form `[base + index*scale + disp]`
- Reserve uninitialized space in `.bss`
- Understand the difference between a label’s address and the value stored at that address
- Know that the stack grows downward and is addressed through `rsp`

## Loading and storing

```asm
section .data
    number dq 100

section .text
    mov rax, [number]     ; load 8 bytes from address `number`
    add rax, 23
    mov [number], rax     ; store back
```

The assembler must know the operand size. When it cannot infer it, be explicit:

```asm
mov byte  [buffer], 0
mov word  [buffer], 0
mov dword [buffer], 0
mov qword [number], 99
```

A bare label in most contexts means “the address of”. Square brackets mean “the value at that address”.

```asm
mov rax, number       ; rax = address of number
mov rax, [number]     ; rax = value stored at number
```

## Addressing with registers

x86-64 memory operands support:

```text
[base + index * scale + displacement]
```

- `base` and `index` are registers
- `scale` is 1, 2, 4, or 8
- `displacement` is a constant

```asm
section .data
    table dq 10, 20, 30, 40, 50

; load table[3]  (0-based)
    mov rbx, 3
    mov rax, [table + rbx * 8]
```

This is the natural way to index arrays of 8-byte elements.

## Uninitialized data (`.bss`)

```asm
section .bss
    buffer resb 64        ; 64 bytes
    count  resq 1         ; one quadword
```

`.bss` does not occupy space in the object file; the OS allocates zeroed pages at load time.

## Stack memory (first look)

`rsp` holds the stack pointer. The stack grows toward lower addresses.

```asm
push rax          ; rsp -= 8; store rax at [rsp]
pop  rbx          ; load rbx from [rsp]; rsp += 8
```

You can also address relative to `rsp` or `rbp` (frame pointer). Detailed stack discipline appears in the next lessons and in the ABI lesson.

## Common mistakes

1. Forgetting brackets: `mov rax, number` vs `mov rax, [number]`
2. Wrong size: writing a byte where a quadword was expected
3. Using a scale that does not match the element size
4. Accessing past the end of a defined buffer

## Practice

1. Store three different values in three `dq` variables; load them, add them, store the sum in a fourth.
2. Build a 5-element `dq` array and print (or exit with) the element at a register index.
3. Reserve a 32-byte buffer in `.bss`, fill the first 8 bytes with a pattern, and read them back.
4. Use `push` / `pop` to swap two registers without a third register (think carefully).

## Review questions

1. What is the difference between `mov rax, label` and `mov rax, [label]`?
2. In `[rbx + rcx*4 + 16]`, what does each part contribute?
3. Why does `.bss` not increase the size of the object file the way `.data` does?
4. Which direction does the stack grow on x86-64?

## Key ideas

Memory operands need a known size and a correct address calculation. Labels are addresses; brackets fetch or store the value at an address. Prefer explicit sizes when the assembler might be ambiguous.
