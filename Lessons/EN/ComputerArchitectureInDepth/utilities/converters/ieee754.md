# IEEE 754 Floating-Point Reference

**Supports:** Lesson 1.3 – Data Representation, Deep Dive 09

---

## 1. Binary formats (summary)

| Format            | Total bits | Sign | Exponent | Fraction | Bias | ≈ Decimal digits |
|-------------------|------------|------|----------|----------|------|------------------|
| binary16 (half)   | 16         | 1    | 5        | 10       | 15   | ~3.3             |
| binary32 (single) | 32         | 1    | 8        | 23       | 127  | ~7.2             |
| binary64 (double) | 64         | 1    | 11       | 52       | 1023 | ~15.9            |

The stored field is the **fraction**; for normal numbers the leading 1 is implicit (hidden bit).

---

## 2. Value interpretation

### Normal numbers (exponent ≠ 0 and ≠ all-1s)

\[
(-1)^s \times 1.f \times 2^{e-\text{bias}}
\]

### Subnormal numbers (exponent field = 0, fraction ≠ 0)

\[
(-1)^s \times 0.f \times 2^{1-\text{bias}}
\]

Allows gradual underflow toward zero.

### Special values (exponent field = all 1s)

| Fraction | Meaning            |
|----------|--------------------|
| all 0s   | ±Infinity       |
| non-zero | NaN (Not a Number) |

- Distinct \(+0\) and \(-0\) exist.
- Quiet NaN vs signalling NaN is distinguished by bits inside the fraction field (implementation-defined details).

---

## 3. Common binary32 bit patterns

| Decimal   | Hex (big-endian) | Notes                    |
|-----------|------------------|--------------------------|
| +0.0      | 00000000         |                          |
| −0.0      | 80000000         |                          |
| 1.0       | 3F800000         |                          |
| −1.0      | BF800000         |                          |
| 2.0       | 40000000         |                          |
| 0.5       | 3F000000         |                          |
| 0.1       | 3DCCCCCD         | approximate              |
| −0.1      | BDCCCCCD         |                          |
| π (approx)| 40490FDB         |                          |
| +∞        | 7F800000         |                          |
| −∞        | FF800000         |                          |
| NaN       | 7FC00000         | common quiet NaN         |
| smallest normal | 00800000   | ≈ 1.175 × 10⁻³⁸          |
| largest finite  | 7F7FFFFF   | ≈ 3.403 × 10³⁸           |

---

## 4. Decoding example (binary32)

Take the bit pattern `0x40490FDB` (approximate π).

```
0100 0000 0100 1001 0000 1111 1101 1011
│└───────┘└───────────────────────────┘
s   exp=128     fraction
```

- Sign = 0 → positive  
- Biased exponent = 128 → true exponent = 128 − 127 = 1  
- Significand = 1 + fraction ≈ 1.570796…  
- Value ≈ \(1.570796 \times 2^1 ≈ 3.14159\)

---

## 5. Rounding modes

| Mode                           | Behaviour                     | Typical use              |
|--------------------------------|-------------------------------|--------------------------|
| Round to nearest, ties to even | Default                       | Almost all application code |
| Round toward 0                 | Truncation                    | Some integer conversions |
| Round toward +∞                | Ceiling                       | Interval arithmetic      |
| Round toward −∞                | Floor                         | Interval arithmetic      |

---

## 6. Classic precision gotcha

```text
0.1 + 0.2 == 0.30000000000000004   (binary64)
```

Neither 0.1 nor 0.2 has an exact finite binary representation. The sum of the two rounded values is therefore not exactly 0.3.

**Rule of thumb:** Never compare floating-point values for exact equality; use a small tolerance (epsilon) appropriate to the magnitude of the numbers.

---

## 7. Useful limits

| Format   | Smallest positive normal | Largest finite     | Machine ε (ulp of 1.0) |
|----------|--------------------------|--------------------|------------------------|
| binary32 | ≈ 1.18 × 10⁻³⁸           | ≈ 3.40 × 10³⁸      | ≈ 1.19 × 10⁻⁷          |
| binary64 | ≈ 2.23 × 10⁻³⁰⁸          | ≈ 1.80 × 10³⁰⁸     | ≈ 2.22 × 10⁻¹⁶         |

Machine epsilon is the difference between 1.0 and the next representable value greater than 1.0.

---

## 8. Quick practice

1. What is the binary32 representation of −2.0?
2. Is the bit pattern `0x7F800001` a normal number, infinity, or NaN?
3. Why can `0.1 + 0.2` never equal exactly `0.3` in binary floating-point?
4. What is the true exponent of the binary32 number whose biased exponent field is 130?

<details>
<summary>Answers</summary>

1. `0xC0000000`
2. NaN (exponent all 1s, fraction non-zero)
3. Both 0.1 and 0.2 are repeating fractions in binary and are rounded when stored.
4. \(130 - 127 = 3\)

</details>
