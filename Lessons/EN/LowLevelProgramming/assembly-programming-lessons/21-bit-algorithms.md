# Lesson 21: Bit-Level Algorithms and Cryptographic Caution

## Learning objectives

- Implement practical bit algorithms: population count, isolate lowest set bit, bit reverse sketches
- Use hardware instructions when available (`popcnt`, `bsf`/`bsr`, BMI extensions conceptually)
- Build endianness conversion helpers carefully
- State clearly why educational bit tricks are **not** cryptography

## Prerequisites

Bit manipulation basics (intermediate Lesson 12) and comfort with shifts and masks.

## Core patterns (recap and extend)

```asm
; n & (n - 1)  clears the lowest set bit
; n & -n       isolates the lowest set bit
; popcount     loop: clear lowest set bit until zero, counting iterations
```

```asm
; software popcount sketch (rdi = value, rax = count)
popcount64:
    xor  eax, eax
    test rdi, rdi
    jz   .done
.loop:
    inc  eax
    mov  rcx, rdi
    dec  rcx
    and  rdi, rcx
    jnz  .loop
.done:
    ret
```

Hardware `popcnt` (when available) is shorter and faster—probe features or accept a baseline CPU requirement.

## Endian conversion

Network protocols often use big-endian. On little-endian x86-64 you may need `bswap`:

```asm
bswap eax          ; reverse bytes of 32-bit value
```

Always document the intended byte order of on-wire formats.

## Constant-time caution

Code that branches on secret bits can leak through timing. Real cryptographic implementations strive for **constant-time** behavior with respect to secrets. A classroom popcount that early-exits on zero is fine for performance demos and **not** fine for hashing passwords or processing secret keys.

## What this lesson is not

| Educational bit code | Real cryptography |
|----------------------|-------------------|
| Hash-like mixes for hash tables | Password hashing (Argon2, scrypt, …) |
| Fast parity / checksum sketches | Authenticated encryption |
| ad-hoc “xor encryption” | Protocols reviewed by experts |

Do not ship secret-handling systems based on improvised Assembly mixes.

## Practice

1. Implement software popcount; compare with the `popcnt` instruction if your CPU supports it.
2. Byte-swap a 32-bit value; verify against a known big-endian encoding.
3. Count trailing zeros using a loop or `bsf`; define behavior for zero input.
4. Write a function that sets, clears, and toggles bit *k* of a 64-bit word.
5. In comments, explain one timing side channel that a naïve password checker might have.

## Review questions

1. What does `n & (n - 1)` do to the binary representation of *n*?
2. Why might hardware `popcnt` be preferable to a loop?
3. When is `bswap` relevant in systems programming?
4. Why is “xor with a key” not sufficient for modern encryption needs?

## Key ideas

Bit algorithms are powerful for performance, encoding, and low-level control. Cryptography requires dedicated designs, constant-time discipline, and review—not ad-hoc bit twiddling alone.
