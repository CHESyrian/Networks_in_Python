# Deep Dive — IEEE 754 Floating-Point in Practice

**Expands:** Lesson 1.3 (Data Representation)  
**Estimated time:** 60–75 minutes  

---

## Goal

Move beyond the basic sign/exponent/significand picture to the concrete behaviours that programmers actually encounter: rounding, denormals, NaNs, and the classic `0.1 + 0.2 ≠ 0.3` phenomenon.

---

## 1. Binary Fractions

Any finite binary fraction has the form:

\[
\sum_{k=1}^{n} d_k \cdot 2^{-k} \quad (d_k \in \{0,1\})
\]

Many simple decimal fractions (0.1, 0.2, 0.3, \ldots) are **repeating** in binary and therefore cannot be represented exactly with a finite number of significand bits.

Example:

```
0.1₁₀ ≈ 0.00011001100110011…₂  (repeating)
```

When stored in a `float` or `double` it is rounded to the nearest representable value.

---

## 2. Rounding Modes (IEEE 754)

| Mode                      | Behaviour |
|---------------------------|-----------|
| Round to nearest, ties to even (default) | Ordinary arithmetic |
| Round toward 0            | Truncation |
| Round toward +∞           | Ceiling |
| Round toward −∞           | Floor |

The default mode is carefully chosen so that long sequences of additions do not systematically drift in one direction.

---

## 3. Denormal (Subnormal) Numbers

When the exponent field is all zeros the number is interpreted as:

\[
(-1)^s \times 0.fraction \times 2^{1-\text{bias}}
\]

instead of the normal \(1.fraction\).  
This allows a gradual underflow toward zero instead of an abrupt flush to zero, at the cost of slower handling on many implementations.

---

## 4. Special Values

| Exponent     | Fraction | Meaning          |
|--------------|----------|------------------|
| all 1s       | 0        | ±∞             |
| all 1s       | ≠ 0      | NaN (Not a Number) |
| all 0s       | 0        | ±0             |
| all 0s       | ≠ 0      | denormal         |

**NaN propagation** – most operations involving a NaN produce a NaN.  
This lets a long computation finish and still indicate that something went wrong.

---

## 5. Why `0.1 + 0.2 ≠ 0.3`

```c
#include <stdio.h>
int main(void) {
    double a = 0.1, b = 0.2, c = 0.3;
    printf("%.17f\n", a + b);   // 0.30000000000000004
    printf("%d\n", (a + b) == c); // 0 (false)
}
```

Both 0.1 and 0.2 are already rounded when stored. Their sum is the floating-point sum of those rounded values, which is not identical to the rounded value of 0.3.

---

## 6. Practical Advice

- Never test floating-point results for exact equality; use an epsilon appropriate to the magnitude.
- Be aware that intermediate precision may be higher than the declared type (historical x87 behaviour).
- For decimal-centric financial calculations consider decimal floating-point or fixed-point libraries.
- Fused multiply-add (FMA) can improve accuracy by avoiding an intermediate rounding.

---

## Exercises

1. Why is “ties to even” preferred over “ties away from zero”?  
2. What is the largest finite IEEE-754 single-precision value (approximately)?  
3. Give one reason denormals are useful and one reason they are sometimes disabled.

**Answers**  
1. It avoids systematic statistical bias in long summations.  
2. Roughly \(3.4 \times 10^{38}\).  
3. Useful: gradual underflow. Sometimes disabled: performance (denormal handling can be microcoded and slow).

---

*End of Deep Dive – IEEE 754 Floating-Point*
