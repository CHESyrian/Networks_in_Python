# Lesson 5: Loops, Procedures, and the Stack

## Learning objectives

- Write counted and condition-controlled loops with `dec` / `jnz` (and similar)
- Define procedures with `call` and `ret`
- Follow the basic System V AMD64 argument and return-value conventions
- Understand that `call` pushes a return address and `ret` pops it
- Preserve callee-saved registers when required

## A counted loop

```asm
    mov rcx, 5
.loop:
    ; body
    dec rcx
    jnz .loop
```

`dec` updates ZF; `jnz` continues while the counter is not zero. Prefer explicit `dec` + `jnz` over the old `loop` instruction — it is clearer and usually faster.

A sum example:

```asm
    xor rax, rax          ; sum = 0
    mov rcx, 10           ; i = 10
.sum_loop:
    add rax, rcx
    dec rcx
    jnz .sum_loop
    ; rax == 55
```

## Procedures with `call` and `ret`

```asm
; Input:  rdi = value
; Output: rax = value * value
square:
    mov rax, rdi
    imul rax, rax
    ret

; caller
    mov rdi, 6
    call square
    ; rax == 36
```

`call` pushes the address of the next instruction onto the stack and jumps to the target. `ret` pops that address into `rip` and resumes.

## System V AMD64 calling convention (essentials)

For integer and pointer arguments on Linux:

| Order | Register |
|-------|----------|
| 1st | `rdi` |
| 2nd | `rsi` |
| 3rd | `rdx` |
| 4th | `rcx` |
| 5th | `r8` |
| 6th | `r9` |

- Return value: `rax` (and `rdx` for 128-bit results)
- **Callee-saved** (must restore if used): `rbx`, `rbp`, `r12`–`r15`
- **Caller-saved** (may be overwritten by the callee): `rax`, `rcx`, `rdx`, `rsi`, `rdi`, `r8`–`r11`
- Stack alignment: before a `call`, `rsp` should be 16-byte aligned (the `call` itself pushes 8 bytes)

For small standalone programs that never call the C library you can be more relaxed, but learning the ABI early prevents pain when you mix with C.

## Simple stack frame (preview)

```asm
my_proc:
    push rbp
    mov  rbp, rsp
    ; local space:  sub rsp, 32
    ; ... work ...
    mov  rsp, rbp
    pop  rbp
    ret
```

Detailed frame layout and local variables appear in intermediate lessons.

## Practice

1. Write a procedure `sum_n` that receives `n` in `rdi` and returns `1+2+…+n` in `rax`.
2. Write a loop that counts from 1 to 20 and exits with the count of multiples of 3.
3. Implement `max2` that returns the larger of two signed values passed in `rdi` and `rsi`.
4. Call a procedure that uses `rbx`; save and restore `rbx` correctly.

## Review questions

1. What does `call` push onto the stack?
2. Which registers hold the first three integer arguments?
3. What is a callee-saved register?
4. Why is `dec rcx / jnz` preferred over the `loop` instruction for clarity?

## Key ideas

Loops need a clear counter or condition update. Procedures communicate through registers according to the ABI; respect callee-saved registers so callers can rely on them.
