# Lesson 1.4 — Boolean Algebra

**Module:** 1 – Foundations of Computing  
**Chapter:** 4  
**Estimated Time:** 120–150 minutes  
**Level:** Beginner  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Work with Boolean variables and the three basic operations (AND, OR, NOT).
2. Construct and interpret truth tables.
3. Apply the fundamental laws of Boolean algebra, including De Morgan’s theorems.
4. Simplify simple Boolean expressions.
5. Understand why Boolean algebra is the foundation of digital circuits.

---

## Prerequisites

- Lessons 1.1–1.3 completed
- Comfortable with the idea that computers use only two values (0 and 1)

---

## 1. Boolean Variables and Constants

Boolean algebra deals with variables that can take only two values:

- **True** / **1** / **High**
- **False** / **0** / **Low**

We usually write Boolean variables as single letters: A, B, C, X, Y…

Constants are simply 0 and 1.

---

## 2. The Three Basic Operations

### AND (Conjunction)

Written: A ∧ B or A · B or AB or A AND B

Result is 1 only when **both** inputs are 1.

| A | B | A AND B |
|---|---|---------|
| 0 | 0 | 0       |
| 0 | 1 | 0       |
| 1 | 0 | 0       |
| 1 | 1 | 1       |

### OR (Disjunction)

Written: A ∨ B or A + B or A OR B

Result is 1 when **at least one** input is 1.

| A | B | A OR B |
|---|---|--------|
| 0 | 0 | 0      |
| 0 | 1 | 1      |
| 1 | 0 | 1      |
| 1 | 1 | 1      |

### NOT (Negation / Complement)

Written: ¬A or A' or Ā or NOT A

Simply flips the value.

| A | NOT A |
|---|-------|
| 0 | 1     |
| 1 | 0     |

---

## 3. Exclusive OR (XOR)

Written: A ⊕ B

Result is 1 when the inputs are **different**.

| A | B | A XOR B |
|---|---|---------|
| 0 | 0 | 0       |
| 0 | 1 | 1       |
| 1 | 0 | 1       |
| 1 | 1 | 0       |

XOR is extremely useful for comparison, parity, and addition circuits.

---

## 4. Truth Tables

A truth table lists every possible combination of input values and the corresponding output.

For *n* variables there are 2ⁿ rows.

Example: expression F = A · B + C

| A | B | C | A·B | F = A·B + C |
|---|---|---|-----|-------------|
| 0 | 0 | 0 | 0   | 0           |
| 0 | 0 | 1 | 0   | 1           |
| 0 | 1 | 0 | 0   | 0           |
| 0 | 1 | 1 | 0   | 1           |
| 1 | 0 | 0 | 0   | 0           |
| 1 | 0 | 1 | 0   | 1           |
| 1 | 1 | 0 | 1   | 1           |
| 1 | 1 | 1 | 1   | 1           |

---

## 5. Boolean Expressions

We can combine the basic operations to form more complex expressions.

Operator precedence (highest to lowest):

1. NOT
2. AND
3. OR / XOR

Parentheses are used freely to make the intended meaning clear.

---

## 6. Fundamental Laws of Boolean Algebra

These laws allow us to transform and simplify expressions.

**Identity laws**  
A + 0 = A  
A · 1 = A

**Null laws**  
A + 1 = 1  
A · 0 = 0

**Idempotent laws**  
A + A = A  
A · A = A

**Complement laws**  
A + A' = 1  
A · A' = 0

**Commutative laws**  
A + B = B + A  
A · B = B · A

**Associative laws**  
(A + B) + C = A + (B + C)  
(A · B) · C = A · (B · C)

**Distributive laws**  
A · (B + C) = A·B + A·C  
A + (B · C) = (A + B) · (A + C)   ← this one is special to Boolean algebra

**Absorption laws**  
A + A·B = A  
A · (A + B) = A

---

## 7. De Morgan’s Theorems

Two of the most useful identities:

1. (A · B)' = A' + B'  
2. (A + B)' = A' · B'

In words:

- The negation of an AND is the OR of the negations.
- The negation of an OR is the AND of the negations.

These theorems let us push negations inward or convert between AND-OR and NAND/NOR forms (important for circuit design).

---

## 8. Simplification of Boolean Expressions

Goal: obtain an expression with the fewest possible operators (or the simplest circuit).

Example 1:

```
F = A·B + A·B'
  = A·(B + B')          (distributive)
  = A·1                 (complement)
  = A                   (identity)
```

Example 2:

```
F = (A + B)' + (A' · B)
  = A'·B' + A'·B        (De Morgan)
  = A'·(B' + B)         (distributive)
  = A'·1
  = A'
```

---

## Why Boolean Algebra Matters

Every digital circuit — from the simplest gate to a multi-core CPU — is an implementation of Boolean functions.  
The ability to write, understand, and simplify Boolean expressions is the mathematical foundation of all digital design.

In the next module we will turn these expressions into actual logic gates and circuits.

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| Boolean variable  | Variable that can be only 0 or 1 |
| AND, OR, NOT      | The three fundamental Boolean operations |
| XOR               | Exclusive OR — true when inputs differ |
| Truth table       | Table showing all possible input combinations and the output |
| De Morgan’s theorems | Rules for negating AND and OR expressions |
| Boolean simplification | Rewriting an expression into a simpler equivalent form |

---

## Formative Exercises

### Exercise 1
Construct the truth table for F = A XOR B XOR C (you may use intermediate columns).

**Answer (partial):**  
There are 8 rows. F is 1 when an odd number of inputs are 1.

### Exercise 2
Simplify: F = A·B + A·B' + A'·B

**Answer:**  
```
F = A·(B + B') + A'·B = A + A'·B = (A + A')·(A + B) = 1·(A + B) = A + B
```
(or by observation: it is 0 only when A=0 and B=0)

### Exercise 3
Apply De Morgan’s theorem to (A + B·C)'

**Answer:**  
A' · (B·C)' = A' · (B' + C')

### Exercise 4
Prove using a truth table that A + A·B = A (absorption law).

**Answer:**  
| A | B | A·B | A + A·B |
|---|---|-----|---------|
| 0 | 0 | 0   | 0       |
| 0 | 1 | 0   | 0       |
| 1 | 0 | 0   | 1       |
| 1 | 1 | 1   | 1       |
The last column equals A.

### Exercise 5
Why can the distributive law A + (B·C) = (A+B)·(A+C) be true in Boolean algebra but not in ordinary algebra?

**Answer:**  
Because in Boolean algebra the only values are 0 and 1, and the operations have different properties (idempotence, complement, etc.). Ordinary algebra does not have these restrictions.

---

## Summary

- Boolean algebra is the mathematics of two-valued logic.
- The three basic operations AND, OR, NOT are sufficient to express any Boolean function.
- Truth tables, algebraic laws, and De Morgan’s theorems are the main tools for analysis and simplification.
- Every digital circuit is a physical realization of one or more Boolean functions.

---

## Checkpoint 1 — Foundations of Computing

You have now completed Module 1. Before moving on, make sure you can:

1. Explain the difference between Von Neumann and Harvard architectures.
2. Convert freely between decimal, binary, and hexadecimal.
3. Represent signed integers with two’s complement and detect overflow.
4. Describe how text and floating-point numbers are stored.
5. Simplify simple Boolean expressions and apply De Morgan’s theorems.

If any of these feel weak, review the corresponding lesson before continuing.

---

## Next Module

**Module 2 — Digital Logic and Circuit Design**  
We turn Boolean algebra into real electronic components: gates, combinational circuits, sequential circuits, and the building blocks of memory.

---

*End of Lesson 1.4*
