# Lesson 1.2 — Number Systems and Arithmetic

**Module:** 1 – Foundations of Computing  
**Chapter:** 2  
**Estimated Time:** 180–210 minutes  
**Level:** Beginner  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Convert integers freely among decimal, binary, octal and hexadecimal.
2. Perform addition and subtraction in binary, including the handling of carries and borrows.
3. Represent signed integers using two’s complement and explain why this representation is universal in modern CPUs.
4. Detect and explain integer overflow and underflow.
5. State the exact numeric ranges of common two’s-complement widths (8, 16, 32, 64 bits).
6. Explain why hexadecimal is the preferred human notation for binary values in programming and debugging.

---

## Prerequisites

- Lesson 1.1 completed
- Comfortable with ordinary decimal arithmetic and the idea of place value

---

## 1. Why Different Number Systems?

Human beings naturally count in **base 10** (decimal) because we have ten fingers.  
Digital electronic circuits have two stable states (high voltage / low voltage, on / off). Consequently every modern computer uses **base 2** (binary) as its native representation.

Two further bases are important for human beings who work with computers:

- **Octal (base 8)** — each digit corresponds exactly to three binary digits. Historically important; still appears in Unix file-permission notation.
- **Hexadecimal (base 16)** — each digit corresponds exactly to four binary digits. This is the dominant notation used by programmers, debuggers and hardware documentation.

---

## 2. Place-Value Systems in General

Any positional number system with base \( b \) expresses a value as:

\[
d_n d_{n-1} \dots d_1 d_0 = d_n\cdot b^n + d_{n-1}\cdot b^{n-1} + \dots + d_1\cdot b^1 + d_0\cdot b^0
\]

The same principle applies to every base we will meet.

---

## 3. Binary (Base 2)

Digits: 0 and 1 only.  
Powers of two that you should know by heart:

| Power | Value   | Power | Value    |
|-------|---------|-------|----------|
| 2⁰    | 1       | 2⁸    | 256      |
| 2¹    | 2       | 2⁹    | 512      |
| 2²    | 4       | 2¹⁰   | 1 024    |
| 2³    | 8       | 2¹²   | 4 096    |
| 2⁴    | 16      | 2¹⁶   | 65 536   |
| 2⁵    | 32      | 2²⁰   | ≈ 1 million |
| 2⁶    | 64      | 2³⁰   | ≈ 1 billion |
| 2⁷    | 128     | 2³²   | ≈ 4 billion |

**Example**  
\( 101101_2 = 32+8+4+1 = 45_{10} \)

---

## 4. Hexadecimal (Base 16)

Digits: 0–9, A (=10), B (=11), C (=12), D (=13), E (=14), F (=15).  
One hexadecimal digit = exactly four bits (a **nibble**).

Conversion between binary and hexadecimal is therefore a simple grouping exercise:

```
Binary:   1101 1010 1111 0011
Hex:        D    A    F    3     →  0xDAF3
```

Programmers almost always write binary constants in hexadecimal because the notation is compact and the conversion is mental.

---

## 5. Conversion Algorithms

### Decimal → Binary (repeated division by 2)

```
25 ÷ 2 = 12  remainder 1
12 ÷ 2 =  6  remainder 0
 6 ÷ 2 =  3  remainder 0
 3 ÷ 2 =  1  remainder 1
 1 ÷ 2 =  0  remainder 1
Read remainders upward → 11001₂
```

### Binary → Decimal  
Sum the powers of two that correspond to 1-bits.

### Decimal → Hexadecimal (repeated division by 16)

```
255 ÷ 16 = 15  remainder 15 (F)
 15 ÷ 16 =  0  remainder 15 (F)  →  0xFF
```

### Hexadecimal ↔ Binary  
Group bits in fours; each group becomes one hex digit (or vice-versa).

---

## 6. Binary Addition

The addition table is tiny:

| A | B | Sum | Carry |
|---|---|-----|-------|
| 0 | 0 | 0   | 0     |
| 0 | 1 | 1   | 0     |
| 1 | 0 | 1   | 0     |
| 1 | 1 | 0   | 1     |
| 1 | 1 | 1*  | 1     |  (* when there is already a carry-in)

**Worked example**

```
    1 1 1 1        ← carries
    0 1 0 1 1      (11)
  + 0 0 1 1 0      (6)
  -----------
    1 0 0 0 1      (17)
```

---

## 7. Signed Integers — Two’s Complement

Modern computers almost universally represent negative integers with **two’s complement**.

### Algorithm to obtain the two’s-complement representation of −N

1. Write the positive value N in binary (using the desired bit width).
2. Invert every bit (this produces the one’s complement).
3. Add 1.

![Two’s complement of −5](../diagrams/05-twos-complement.png)

### Why two’s complement is dominant

- Addition and subtraction use exactly the same hardware circuit.
- There is only one representation of zero (all bits zero).
- The sign bit is the most-significant bit: 0 = non-negative, 1 = negative.
- The numeric range for an *n*-bit two’s-complement number is  
  \([-2^{n-1},\ 2^{n-1}-1]\).

| Width | Minimum          | Maximum         |
|-------|------------------|-----------------|
| 8-bit | −128             | +127            |
| 16-bit| −32 768          | +32 767         |
| 32-bit| −2 147 483 648   | +2 147 483 647  |
| 64-bit| −2⁶³             | +2⁶³−1          |

---

## 8. Integer Overflow and Underflow

When the mathematical result of an operation lies outside the representable range, **overflow** (or underflow) occurs.

**Classic 8-bit signed example**

```
  0111 1111     (+127)
+ 0000 0001     (+1)
-----------
  1000 0000     (−128)   ← overflow; the sign bit has flipped
```

In most systems languages (C, C++, Rust in release mode, etc.) integer overflow is **silent**: the hardware simply wraps around according to modular arithmetic. Detecting overflow is the programmer’s responsibility (or the language’s, if it chooses to check).

---

## 9. Practical Remarks

- When you inspect memory with a debugger you will almost always see hexadecimal.
- Network protocols traditionally use big-endian byte order; x86/x86-64 and most ARM configurations use little-endian. Always be aware of endianness when interpreting multi-byte integers (covered in the next lesson).
- For bit-width calculations it is useful to remember that \(2^{10} \approx 10^3\), \(2^{20} \approx 10^6\), \(2^{30} \approx 10^9\).

---

## Key Terms

| Term               | Definition |
|--------------------|------------|
| Binary             | Base-2 number system |
| Hexadecimal (hex)  | Base-16; one digit = 4 bits |
| Nibble             | 4 bits |
| Two’s complement   | Dominant representation of signed integers |
| Sign bit           | Most-significant bit that indicates sign |
| Overflow           | Result cannot be represented in the chosen bit width |
| Unsigned           | Representation that admits only non-negative values |

---

## Formative Exercises

### Exercise 1
Perform the following conversions:

1. \(45_{10}\) → binary and hexadecimal  
2. \(0x2F\) → binary and decimal  
3. \(1101101_2\) → decimal and hexadecimal  
4. \(200_{10}\) → hexadecimal  

**Answers**  
1. \(101101_2 = 0x2D\)  
2. \(0010\,1111_2 = 47_{10}\)  
3. \(109_{10} = 0x6D\)  
4. \(0xC8\)

### Exercise 2
Add the 8-bit numbers \(0010\,1101\) and \(0001\,1110\). Show carries.

**Answer**  
```
  0011 1011   (carries)
  0010 1101
+ 0001 1110
-----------
  0100 1011   (= 75₁₀)
```

### Exercise 3
Represent −25 in 8-bit two’s complement. Show every step.

**Answer**  
```
+25 = 0001 1001
Invert = 1110 0110
+1     = 1110 0111
```

### Exercise 4
What is the range of a 12-bit two’s-complement integer?

**Answer**  
\(-2^{11}\) to \(2^{11}-1\) = −2048 to +2047

### Exercise 5 (deeper)
A 32-bit unsigned counter is incremented every microsecond. How long does it take before the counter overflows back to zero? Express the answer in minutes or hours.

**Answer**  
\(2^{32}\) µs ≈ 4295 s ≈ 71.6 minutes.

### Exercise 6 (deeper)
Explain why two’s complement addition works correctly for both positive and negative numbers without needing separate circuits.

**Answer**  
Because two’s complement encodes numbers so that ordinary binary addition (modulo \(2^n\)) produces the mathematically correct result within the representable range. The same adder hardware therefore serves for addition and for subtraction (by adding the two’s complement of the subtrahend).

---

## Summary

- Computers use binary because their circuits have two stable states.
- Hexadecimal is the human-friendly shorthand for binary.
- Two’s complement is the universal modern representation of signed integers; it permits a single adder circuit for both addition and subtraction.
- Overflow is usually silent; understanding the numeric limits of each width is essential for correct low-level programming.

---

## Next Lesson

**Lesson 1.3 — Data Representation**  
How bits are organised into bytes and words, how characters and floating-point numbers are encoded, and why byte order (endianness) matters.

---

*End of Lesson 1.2*
