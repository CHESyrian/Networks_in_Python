# Lesson 1.3 — Data Representation

**Module:** 1 – Foundations of Computing  
**Chapter:** 3  
**Estimated Time:** 120–150 minutes  
**Level:** Beginner  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain the relationship between bits, bytes, and words.
2. Describe how characters are encoded (ASCII and Unicode).
3. Understand how integers are stored in memory.
4. Explain the IEEE 754 floating-point format at a conceptual level.
5. Define endianness and show why it matters.
6. Relate common data types to their typical sizes in memory.

---

## Prerequisites

- Lesson 1.1 and Lesson 1.2 completed
- Comfortable with binary and hexadecimal

---

## 1. Bits, Bytes, and Words

- **Bit** — the smallest unit of information: 0 or 1.
- **Byte** — a group of 8 bits. This is the fundamental addressable unit in almost all modern computers.
- **Word** — the natural unit of data a particular CPU is designed to process in one operation. Common word sizes today are 32-bit and 64-bit.

```
1 bit     →  0 or 1
1 nibble  →  4 bits
1 byte    →  8 bits
1 word    →  usually 32 or 64 bits (machine-dependent)
```

Memory is almost always addressed in **bytes**. Even if a CPU works with 64-bit words, each individual address still refers to one byte.

---

## 2. Character Encoding: ASCII and Unicode

Computers only store numbers. To store text we assign a number to each character.

### ASCII (American Standard Code for Information Interchange)

- 7-bit code (0–127)
- Covers English letters, digits, punctuation, and control characters
- Extended ASCII (8-bit) added more symbols but was never standardized globally

Examples:

| Character | Decimal | Hex  | Binary    |
|-----------|---------|------|-----------|
| A         | 65      | 0x41 | 0100 0001 |
| a         | 97      | 0x61 | 0110 0001 |
| 0         | 48      | 0x30 | 0011 0000 |
| Space     | 32      | 0x20 | 0010 0000 |

### Unicode

ASCII is far too limited for the world’s languages. **Unicode** assigns a unique number (code point) to every character in virtually every writing system.

Common encodings of Unicode:

- **UTF-8** — variable length (1–4 bytes). Compatible with ASCII. Dominant on the web and in modern operating systems.
- **UTF-16** — mostly 2 bytes, sometimes 4. Used internally by Windows and Java.
- **UTF-32** — fixed 4 bytes. Simple but wasteful.

Example: the character “é”

- Unicode code point: U+00E9
- UTF-8 encoding: 0xC3 0xA9 (two bytes)

---

## 3. Integer Representation in Memory

Integers are stored exactly as the binary (or two’s-complement) patterns we learned in the previous lesson.

Important practical points:

- The CPU and the programming language decide the size (8, 16, 32, 64 bits…).
- The memory simply stores the bits; it does not know whether they represent a signed or unsigned integer.
- Alignment: many CPUs prefer (or require) that multi-byte integers start at addresses that are multiples of their size (e.g., a 4-byte integer at an address divisible by 4).

---

## 4. Floating-Point Representation

Real numbers (numbers with fractional parts) cannot be stored exactly with a fixed number of bits for most values. We use an approximation based on scientific notation.

A floating-point number has three parts:

1. **Sign** (1 bit)
2. **Exponent** (biased)
3. **Significand / Mantissa** (the fractional part)

### IEEE 754 Standard

This is the universal standard used by virtually all modern CPUs.

**Single precision (32-bit):**

```
1 bit sign  +  8 bits exponent  +  23 bits significand
```

**Double precision (64-bit):**

```
1 bit sign  +  11 bits exponent  +  52 bits significand
```

Conceptual example (not the exact encoding):

```
−13.25  ≈  −1.10101 × 2³
```

The hardware normalizes the number, stores the exponent with a bias, and stores the fractional bits of the significand.

**Important consequences:**

- Most decimal fractions cannot be represented exactly (e.g., 0.1).
- Floating-point arithmetic is approximate.
- Special values exist: +∞, −∞, NaN (Not a Number).

---

## 5. Endianness: Little-Endian and Big-Endian

When a multi-byte value is stored in memory, the CPU must decide the order of the bytes.

Consider the 32-bit number `0x12345678`:

![Endianness illustration](../diagrams/06-endianness.png)

- **Big-endian** stores the most-significant byte at the lowest address (“big end” first).
- **Little-endian** stores the least-significant byte at the lowest address (“little end” first).

Practical facts:

- **x86 and x86-64** (Intel/AMD) are little-endian.
- Many network protocols and older RISC architectures are big-endian.
- ARM cores are often **bi-endian** (configurable).
- Network byte order is defined as big-endian.

**Why it matters**

When you examine a memory dump, a packet capture, or a binary file format you must know the endianness of the data; otherwise multi-byte integers will be misinterpreted. Most modern debugging tools and language libraries provide helpers to convert between host and network byte order.

---

## 6. Data Types and Memory Size

Typical sizes on a modern 64-bit system (C/C++ Linux x86-64):

| Type          | Size (bytes) | Notes                          |
|---------------|--------------|--------------------------------|
| char          | 1            | Often used for bytes           |
| short         | 2            |                                |
| int           | 4            |                                |
| long          | 8            | (Linux/macOS); 4 on Windows    |
| long long     | 8            |                                |
| float         | 4            | IEEE 754 single                |
| double        | 8            | IEEE 754 double                |
| pointer       | 8            | On 64-bit systems              |

These sizes are **not** guaranteed by the C standard; they are platform conventions. The only guarantees are relative sizes (e.g., `sizeof(long) >= sizeof(int)`).

---

## Key Terms

| Term            | Definition |
|-----------------|------------|
| Bit             | Single binary digit (0 or 1) |
| Byte            | 8 bits — the basic addressable unit |
| Word            | Natural data size of a CPU (32 or 64 bits today) |
| ASCII           | 7-bit character encoding for English text |
| Unicode / UTF-8 | Universal character encoding; UTF-8 is the dominant form |
| IEEE 754        | Standard for binary floating-point arithmetic |
| Endianness      | Byte order used to store multi-byte values |
| Little-endian   | Least significant byte stored at the lowest address |
| Big-endian      | Most significant byte stored at the lowest address |

---

## Formative Exercises

### Exercise 1
How many different values can be represented with 1 byte? With 2 bytes?

**Answer:**  
1 byte → 2⁸ = 256 values  
2 bytes → 2¹⁶ = 65 536 values

### Exercise 2
What is the ASCII code (in decimal and hex) for the letter “Z”?

**Answer:**  
90 decimal, 0x5A hex

### Exercise 3
Show how the 32-bit value 0xAABBCCDD would appear in memory on a little-endian machine and on a big-endian machine (list the four bytes in address order).

**Answer:**  
Little-endian: DD CC BB AA  
Big-endian:    AA BB CC DD

### Exercise 4
Why can the decimal number 0.1 not be represented exactly in binary floating-point?

**Answer:**  
Because 0.1 in binary is a repeating fraction (0.0001100110011…₂). With a finite number of significand bits it must be rounded.

### Exercise 5
A program stores the integer 0x12345678 at address 0x1000 on an x86-64 machine. What byte is stored at address 0x1003?

**Answer:**  
0x12 (little-endian: 78 at 1000, 56 at 1001, 34 at 1002, 12 at 1003)

---

## Summary

- All data in a computer is ultimately bits grouped into bytes.
- Text is stored by mapping characters to numbers (ASCII → Unicode/UTF-8).
- Integers use the binary patterns we already know; floating-point uses the IEEE 754 format.
- Endianness determines the order of bytes in multi-byte values and is a common source of confusion when inspecting memory or network data.
- Knowing the size of data types is essential for understanding memory layout and low-level programming.

---

## Next Lesson

**Lesson 1.4 — Boolean Algebra**  
The mathematical foundation of all digital logic and decision-making inside a computer.

---

*End of Lesson 1.3*
