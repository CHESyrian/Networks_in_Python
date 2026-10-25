# Lesson 12: Bit Manipulation and Integer Algorithms

## Learning objectives

- Use shifts, rotates, AND/OR/XOR/NOT for bit-level work
- Test, set, clear, and toggle individual bits
- Implement common integer tricks (power-of-two checks, isolate lowest set bit)
- Prefer arithmetic that avoids unnecessary branches when clear

## Core instructions

```asm
shl rax, 3          ; logical shift left (*8 if no overflow issues)
shr rax, 1          ; logical shift right
sar rax, 1          ; arithmetic shift right (sign-extends)
rol rax, 1          ; rotate left
and rax, rbx
or  rax, rbx
xor rax, rbx
not rax
test rax, rbx       ; like AND but only updates flags
```

## Common patterns

```asm
; is power of two?  (n > 0 && (n & (n-1)) == 0)
    test rdi, rdi
    jz   .no
    lea  rax, [rdi - 1]
    test rdi, rax
    jnz  .no
    ; yes
.no:

; isolate lowest set bit: n & -n
    mov  rax, rdi
    neg  rax
    and  rax, rdi
```

## Masks

```asm
and al, 0x0F        ; low nibble
or  al, 0x30        ; force ASCII digit range sketch
xor rax, rax        ; zero a register (idiomatic)
```

## Practice

1. Count set bits in a 64-bit value (population count loop).
2. Reverse the bytes of a 32-bit value.
3. Extract bits `[hi:lo]` from a register using shifts and masks.
4. Implement absolute value for a signed 64-bit integer without a branch if you can (or with a clear branch if not).

## Review questions

1. Difference between `shr` and `sar`?
2. What does `test rax, rax` tell you via flags?
3. Why is `xor rax, rax` preferred for zeroing?
4. How do you check whether bit 5 is set?

## Key ideas

Bit operations are the foundation of efficient low-level code. Prefer clear masks and shifts; document signed vs unsigned intent.
