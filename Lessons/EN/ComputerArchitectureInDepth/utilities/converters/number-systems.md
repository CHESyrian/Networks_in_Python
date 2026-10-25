# Number-System Converter Reference

**Supports:** Lesson 1.2 – Number Systems and Arithmetic

---

## 1. Quick conversion table (selected values)

| Decimal | Binary          | Octal | Hex  |
|---------|-----------------|-------|------|
| 0       | 0               | 0     | 0    |
| 1       | 1               | 1     | 1    |
| 2       | 10              | 2     | 2    |
| 3       | 11              | 3     | 3    |
| 4       | 100             | 4     | 4    |
| 5       | 101             | 5     | 5    |
| 6       | 110             | 6     | 6    |
| 7       | 111             | 7     | 7    |
| 8       | 1000            | 10    | 8    |
| 9       | 1001            | 11    | 9    |
| 10      | 1010            | 12    | A    |
| 11      | 1011            | 13    | B    |
| 12      | 1100            | 14    | C    |
| 13      | 1101            | 15    | D    |
| 14      | 1110            | 16    | E    |
| 15      | 1111            | 17    | F    |
| 16      | 10000           | 20    | 10   |
| 32      | 100000          | 40    | 20   |
| 64      | 1000000         | 100   | 40   |
| 128     | 10000000        | 200   | 80   |
| 255     | 11111111        | 377   | FF   |
| 256     | 100000000       | 400   | 100  |
| 512     | 1000000000      | 1000  | 200  |
| 1024    | 10000000000     | 2000  | 400  |
| 2048    | 100000000000    | 4000  | 800  |
| 4096    | 1000000000000   | 10000 | 1000 |
| 65535   | 1111111111111111| 177777| FFFF |

---

## 2. Conversion methods

### Decimal → Binary
Repeatedly divide by 2; record remainders from bottom to top (LSB first).

**Example:** \( 45_{10} \)

```
45 ÷ 2 = 22  remainder 1
22 ÷ 2 = 11  remainder 0
11 ÷ 2 =  5  remainder 1
 5 ÷ 2 =  2  remainder 1
 2 ÷ 2 =  1  remainder 0
 1 ÷ 2 =  0  remainder 1
→ 101101₂
```

### Binary → Decimal
Sum the powers of two that have a 1 bit.

\[
101101_2 = 32 + 8 + 4 + 1 = 45_{10}
\]

### Binary ↔ Hexadecimal
Group bits into **nibbles** (4 bits) from the right. Pad with leading zeros if needed.

```
10110101₂ → 1011 0101 → B5₁₆
```

### Binary ↔ Octal
Group bits into sets of **three** from the right.

```
101101₂ → 101 101 → 55₈
```

### Decimal → Hexadecimal
Repeatedly divide by 16; map remainders 10–15 to A–F.

**Example:** \( 255_{10} = \text{FF}_{16} \)

---

## 3. Powers of two (memorise these)

| Power | Value        | Power | Value          |
|-------|--------------|-------|----------------|
| \(2^0\) | 1          | \(2^{10}\) | 1 024       |
| \(2^1\) | 2          | \(2^{12}\) | 4 096       |
| \(2^2\) | 4          | \(2^{16}\) | 65 536      |
| \(2^3\) | 8          | \(2^{20}\) | ≈ 1 million |
| \(2^4\) | 16         | \(2^{24}\) | ≈ 16 million|
| \(2^5\) | 32         | \(2^{30}\) | ≈ 1 billion |
| \(2^6\) | 64         | \(2^{32}\) | ≈ 4 billion |
| \(2^7\) | 128        | \(2^{64}\) | ≈ 18 × 10¹⁸ |
| \(2^8\) | 256        |         |                |
| \(2^9\) | 512        |         |                |

---

## 4. Two’s-complement ranges

| Width  | Minimum (most negative)      | Maximum (most positive)     |
|--------|------------------------------|-----------------------------|
| 8-bit  | −128                         | +127                        |
| 16-bit | −32 768                      | +32 767                     |
| 32-bit | −2 147 483 648               | +2 147 483 647              |
| 64-bit | −9 223 372 036 854 775 808   | +9 223 372 036 854 775 807  |

**Rule:** For an \(n\)-bit two’s-complement number the range is \([-2^{n-1},\; 2^{n-1}-1]\).

### Obtaining the two’s complement of a number
1. Invert all bits (one’s complement).
2. Add 1.

**Example (8-bit):** \(-5\)

```
+5          = 0000 0101
invert      = 1111 1010
add 1       = 1111 1011   →  −5
```

---

## 5. Sign extension vs zero extension

| Operation        | When used              | Method                              |
|------------------|------------------------|-------------------------------------|
| Sign extension   | Signed values          | Copy the sign bit into all new high-order bits |
| Zero extension   | Unsigned values        | Fill new high-order bits with 0     |

**Example – sign-extend −5 from 8 to 16 bits:**

```
8-bit  −5 = 1111 1011
16-bit −5 = 1111 1111 1111 1011
```

---

## 6. Quick practice (answers below)

1. Convert \(11010110_2\) to hexadecimal and to decimal.
2. Convert \(0x2A\) to binary and to decimal.
3. What is the 8-bit two’s-complement representation of −17?
4. Sign-extend the 8-bit value `1001 0011` to 16 bits.
5. What is the decimal range of a 12-bit two’s-complement number?

<details>
<summary>Answers</summary>

1. \(1101\,0110_2 = \text{D6}_{16} = 214_{10}\)
2. \(0x2A = 0010\,1010_2 = 42_{10}\)
3. \(+17 = 0001\,0001\) → invert \(1110\,1110\) → +1 → \(1110\,1111\)
4. `1111 1111 1001 0011` (sign bit was 1)
5. \([-2^{11},\; 2^{11}-1] = [-2048,\; 2047]\)

</details>
