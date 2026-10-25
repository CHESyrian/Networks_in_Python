# Logic-Gate Truth Tables

**Supports:** Lesson 2.1 – Digital Logic Gates, Lesson 2.2 – Combinational Logic Circuits

---

## 1. Basic one- and two-input gates

### NOT (Inverter)

| A | Y = ¬A |
|---|--------|
| 0 | 1      |
| 1 | 0      |

### AND

| A | B | Y = A ∧ B |
|---|---|-----------|
| 0 | 0 | 0         |
| 0 | 1 | 0         |
| 1 | 0 | 0         |
| 1 | 1 | 1         |

### OR

| A | B | Y = A ∨ B |
|---|---|-----------|
| 0 | 0 | 0         |
| 0 | 1 | 1         |
| 1 | 0 | 1         |
| 1 | 1 | 1         |

### XOR (Exclusive OR)

| A | B | Y = A ⊕ B |
|---|---|-----------|
| 0 | 0 | 0         |
| 0 | 1 | 1         |
| 1 | 0 | 1         |
| 1 | 1 | 0         |

### NAND

| A | B | Y = ¬(A ∧ B) |
|---|---|--------------|
| 0 | 0 | 1            |
| 0 | 1 | 1            |
| 1 | 0 | 1            |
| 1 | 1 | 0            |

### NOR

| A | B | Y = ¬(A ∨ B) |
|---|---|--------------|
| 0 | 0 | 1            |
| 0 | 1 | 0            |
| 1 | 0 | 0            |
| 1 | 1 | 0            |

### XNOR (Equivalence)

| A | B | Y = ¬(A ⊕ B) |
|---|---|--------------|
| 0 | 0 | 1            |
| 0 | 1 | 0            |
| 1 | 0 | 0            |
| 1 | 1 | 1            |

---

## 2. Universal gates

- **NAND** alone can implement any Boolean function.
- **NOR** alone can implement any Boolean function.

This is why many CMOS standard-cell libraries are built primarily from NAND, NOR and inverters.

**NAND as inverter, AND, OR:**

```
NOT  A   = NAND(A, A)
AND  A B = NOT(NAND(A, B))
OR   A B = NAND(NOT(A), NOT(B))
```

---

## 3. De Morgan’s laws

\[
\overline{A \land B} = \overline{A} \lor \overline{B}
\]

\[
\overline{A \lor B} = \overline{A} \land \overline{B}
\]

These identities let you push inversions through gates and often reduce gate count or convert between AND/OR-rich and NAND/NOR-rich realisations.

---

## 4. Three-input examples

### 3-input AND

| A | B | C | Y |
|---|---|---|---|
| 0 | × | × | 0 |
| × | 0 | × | 0 |
| × | × | 0 | 0 |
| 1 | 1 | 1 | 1 |

### 3-input XOR (odd parity)

| A | B | C | Y = A ⊕ B ⊕ C |
|---|---|---|----------------|
| 0 | 0 | 0 | 0              |
| 0 | 0 | 1 | 1              |
| 0 | 1 | 0 | 1              |
| 0 | 1 | 1 | 0              |
| 1 | 0 | 0 | 1              |
| 1 | 0 | 1 | 0              |
| 1 | 1 | 0 | 0              |
| 1 | 1 | 1 | 1              |

Y = 1 when an odd number of inputs are 1.

---

## 5. Useful Boolean identities (selected)

| Identity              | Form                          |
|-----------------------|-------------------------------|
| Identity              | \(A \lor 0 = A\), \(A \land 1 = A\) |
| Null                  | \(A \lor 1 = 1\), \(A \land 0 = 0\) |
| Idempotent            | \(A \lor A = A\), \(A \land A = A\) |
| Complement            | \(A \lor \bar{A} = 1\), \(A \land \bar{A} = 0\) |
| Absorption            | \(A \lor (A \land B) = A\)    |
| Distributive          | \(A \land (B \lor C) = (A \land B) \lor (A \land C)\) |

---

## 6. Quick practice

1. Write the truth table for \(Y = A \land \bar{B}\).
2. Express OR using only NAND gates.
3. Simplify \(\overline{\bar{A} \land B}\) using De Morgan.
4. How many rows does the truth table of a 4-input function have?

<details>
<summary>Answers</summary>

1.  
   | A | B | Y |  
   |---|---|---|  
   | 0 | 0 | 0 |  
   | 0 | 1 | 0 |  
   | 1 | 0 | 1 |  
   | 1 | 1 | 0 |

2. \(A \lor B = \text{NAND}(\text{NAND}(A,A),\;\text{NAND}(B,B))\)

3. \(A \lor \bar{B}\)

4. \(2^4 = 16\)

</details>
