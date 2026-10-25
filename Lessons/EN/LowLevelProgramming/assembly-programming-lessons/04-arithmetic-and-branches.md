# Lesson 4: Arithmetic, Flags, and Branches

## Learning objectives

- Perform integer addition, subtraction, and signed multiplication
- Understand the main status flags: ZF, SF, CF, OF
- Compare values with `cmp` and branch with conditional jumps
- Choose signed vs unsigned jump instructions correctly
- Write simple if/else logic in assembly

## Arithmetic instructions

```asm
mov rax, 20
add rax, 5        ; rax = 25
sub rax, 3        ; rax = 22
inc rax           ; rax = 23
dec rax           ; rax = 22
neg rax           ; two's complement negation
```

Signed multiply (convenient forms):

```asm
imul rax, rax, 10     ; rax = rax * 10
imul rax, rbx         ; rax = rax * rbx
```

Division is more involved (`idiv` / `div` use `rdx:rax` as the dividend). We will use it when needed; for now prefer multiply and shifts for powers of two.

```asm
shl rax, 1            ; unsigned / signed * 2 (if no overflow concerns)
shr rax, 1            ; unsigned / 2
```

## Flags

Many arithmetic and logic instructions update bits in `rflags`. The most important for control flow:

| Flag | Name | Set when |
|------|------|----------|
| ZF | Zero | Result is zero |
| SF | Sign | Result’s high bit is 1 (negative if signed) |
| CF | Carry | Unsigned carry or borrow |
| OF | Overflow | Signed result does not fit in the destination |

`cmp a, b` performs `a - b`, updates flags, and discards the numeric result. It is the usual way to prepare for a conditional jump.

## Conditional jumps

After `cmp` (or another flag-setting instruction):

**Signed** (two’s complement):

| Instruction | Meaning |
|-------------|---------|
| `je` / `jz` | equal / zero |
| `jne` / `jnz` | not equal |
| `jg` / `jnle` | greater (signed) |
| `jge` / `jnl` | greater or equal |
| `jl` / `jnge` | less |
| `jle` / `jng` | less or equal |

**Unsigned**:

| Instruction | Meaning |
|-------------|---------|
| `ja` / `jnbe` | above |
| `jae` / `jnb` | above or equal |
| `jb` / `jnae` | below |
| `jbe` / `jna` | below or equal |

Using a signed jump on unsigned data (or the reverse) is a common source of subtle bugs.

## Conditional example

```asm
    mov rax, 15
    mov rbx, 20
    cmp rax, rbx
    jg  greater
    jl  less
    ; equal path
    mov rcx, 0
    jmp done
greater:
    mov rcx, 1
    jmp done
less:
    mov rcx, -1
done:
    ; rcx holds the comparison result
```

Always have a clear path to the code that follows; missing jumps create fall-through bugs.

## Practice

1. Compare two immediate values and exit with status 0 (equal), 1 (first greater), or 2 (first less).
2. Compute `3 * x + 5` for a value in a register using `imul` and `add`.
3. Test whether a value is even or odd by examining the lowest bit (`test rax, 1` / `jz`).
4. Implement a simple absolute-value routine with `cmp` and a conditional negation.

## Review questions

1. What does `cmp rax, rbx` leave in `rax`?
2. When should you use `jg` instead of `ja`?
3. Which flags does `dec` update? (Does it update CF?)
4. Why is an unconditional `jmp` often needed after a conditional block?

## Key ideas

Arithmetic updates flags; branches read flags. Match signed/unsigned jumps to the meaning of your data, and keep control-flow paths explicit.
