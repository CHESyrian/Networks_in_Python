# Lesson 2.1 — Digital Logic Gates

**Module:** 2 – Digital Logic and Circuit Design  
**Chapter:** 5  
**Estimated Time:** 120–150 minutes  
**Level:** Beginner → Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain what a digital signal is and why binary logic is used.
2. Draw and describe the behaviour of the basic logic gates (AND, OR, NOT, NAND, NOR, XOR, XNOR).
3. Understand why NAND and NOR are called universal gates.
4. Read simple gate-level circuit diagrams.
5. Explain the concept of propagation delay.

---

## Prerequisites

- Module 1 completed (especially Boolean Algebra)
- Understanding of truth tables and Boolean expressions

---

## 1. Digital Signals and Binary Logic

In digital electronics a signal is considered to be in one of two states:

- **Logic High (1)** — usually a voltage close to the supply voltage (e.g., 3.3 V or 5 V)
- **Logic Low (0)** — usually a voltage close to 0 V (ground)

Voltages in between are undefined or transitional. This sharp distinction makes digital circuits highly resistant to noise compared with analogue circuits.

All information inside a modern computer is ultimately represented by these two voltage levels.

---

## 2. The Basic Logic Gates

A **logic gate** is an electronic circuit that implements a Boolean function.  
Each gate has one or more inputs and a single output.

### AND Gate

```
Symbol (IEC / common):

   A ────┐
         │ AND
   B ────┘──── F = A · B
```

Truth table: same as Boolean AND.

### OR Gate

```
   A ────┐
         │ OR
   B ────┘──── F = A + B
```

### NOT Gate (Inverter)

```
   A ────▷○──── F = A'
```

### NAND Gate (NOT-AND)

```
   A ────┐
         │ NAND
   B ────┘○─── F = (A · B)'
```

Output is 0 only when both inputs are 1.

### NOR Gate (NOT-OR)

```
   A ────┐
         │ NOR
   B ────┘○─── F = (A + B)'
```

Output is 1 only when both inputs are 0.

### XOR Gate (Exclusive OR)

```
   A ────┐
         │ XOR
   B ────┘──── F = A ⊕ B
```

### XNOR Gate (Exclusive NOR)

```
   A ────┐
         │ XNOR
   B ────┘○─── F = (A ⊕ B)'
```

Output is 1 when the inputs are the same.

---

## 3. Universal Logic Gates

**NAND** and **NOR** are called **universal gates** because any Boolean function can be implemented using only NAND gates, or only NOR gates.

This is extremely important in practice:

- Manufacturers can optimise a single gate type.
- Many integrated circuits are built predominantly from NAND (or NOR) structures.

Example: building a NOT gate from a NAND gate:

```
A ────┬────
      │ NAND
A ────┘──── A'
```

(Both inputs tied together.)

---

## 4. Gate-Level Circuit Representation

Complex functions are drawn as networks of gates.

Example: F = A·B + C

```
A ────┐
      │ AND
B ────┘────┐
           │ OR ──── F
C ─────────┘
```

When reading diagrams:

- Lines represent wires (signals).
- Crossing lines are connected only if a dot is shown at the intersection.
- The small circle on a gate input or output indicates logical inversion (NOT).

---

## 5. Propagation Delay

Real gates are not instantaneous.  

**Propagation delay (t_pd)** is the time that elapses between a change at the input and the corresponding change at the output.

Typical values (modern CMOS):

- Simple gates: tens to hundreds of picoseconds
- More complex gates or long wires: nanoseconds

Consequences:

- The maximum clock frequency of a circuit is limited by the longest path of delays (the **critical path**).
- Designers must ensure that signals have settled before they are sampled by the next stage (setup and hold times — covered in sequential logic).

Propagation delay is one of the fundamental reasons why higher performance requires both faster transistors and smarter architectural techniques (pipelining, etc.).

---

## Key Terms

| Term               | Definition |
|--------------------|------------|
| Logic gate         | Electronic circuit that implements a Boolean function |
| AND / OR / NOT     | Basic gates corresponding to the three Boolean operations |
| NAND / NOR         | Universal gates — can implement any Boolean function |
| XOR / XNOR         | Exclusive operations; useful for comparison and arithmetic |
| Propagation delay  | Time between input change and output response |
| Critical path      | Longest delay path that limits the maximum clock speed |

---

## Formative Exercises

### Exercise 1
Draw the truth table for a 3-input NAND gate.

**Answer:**  
Output is 0 only when all three inputs are 1; otherwise 1.

### Exercise 2
Show how to build an OR gate using only NAND gates.

**Answer:**  
First invert both inputs with NAND (tied inputs), then NAND the results together, then invert the final result (another NAND with tied inputs).  
(A' · B')' = A + B  (De Morgan)

### Exercise 3
A certain AND gate has a propagation delay of 2 ns. Two such gates are connected in series. What is the minimum delay from the first input to the final output?

**Answer:**  
Approximately 4 ns (ignoring wire delay).

### Exercise 4
Why are NAND gates preferred over AND gates in many integrated-circuit technologies?

**Answer:**  
In CMOS technology a NAND gate is usually simpler (fewer transistors) and faster than an AND gate. AND is typically implemented as NAND followed by an inverter.

### Exercise 5
What is the Boolean expression implemented by the following circuit?

```
A ────┐
      │ XOR
B ────┘────┐
           │ AND ──── F
C ─────────┘
```

**Answer:**  
F = (A ⊕ B) · C

---

## Summary

- Digital circuits operate with two voltage levels representing 0 and 1.
- The basic building blocks are logic gates that implement Boolean operations.
- NAND and NOR are universal; any function can be built from them alone.
- Real gates have propagation delay, which fundamentally limits circuit speed.

---

## Next Lesson

**Lesson 2.2 — Combinational Logic Circuits**  
We combine gates to build useful functions: adders, multiplexers, decoders, and more.

---

*End of Lesson 2.1*
