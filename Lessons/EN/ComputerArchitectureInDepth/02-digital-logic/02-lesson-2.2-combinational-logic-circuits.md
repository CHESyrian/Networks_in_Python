# Lesson 2.2 — Combinational Logic Circuits

**Module:** 2 – Digital Logic and Circuit Design  
**Chapter:** 6  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Distinguish combinational from sequential circuits.
2. Design and analyse half-adders and full-adders.
3. Explain the operation of multiplexers, demultiplexers, encoders, and decoders.
4. Understand comparators and their use.
5. Apply the design process for simple arithmetic and logic circuits.

---

## Prerequisites

- Lesson 2.1 (Digital Logic Gates)
- Boolean algebra (Lesson 1.4)

---

## 1. Combinational Circuit Fundamentals

A **combinational circuit** is one whose outputs depend **only** on the current values of the inputs. There is no memory of past inputs.

```
Inputs ──▶ [ Combinational Logic ] ──▶ Outputs
```

Contrast with sequential circuits (next lesson), which have memory elements and whose outputs can depend on past history.

Design process for combinational circuits:

1. Specify the desired behaviour (truth table or equations).
2. Simplify the Boolean expressions.
3. Map the expressions onto available gates.
4. Verify the design (simulation or truth-table check).

---

## 2. Half Adders

A **half adder** adds two single bits (A and B) and produces:

- Sum (S)
- Carry-out (Cout)

Truth table:

| A | B | S | Cout |
|---|---|---|------|
| 0 | 0 | 0 | 0    |
| 0 | 1 | 1 | 0    |
| 1 | 0 | 1 | 0    |
| 1 | 1 | 0 | 1    |

Boolean equations:

- S = A ⊕ B
- Cout = A · B

```
A ────┬─────────────┐
      │             │ XOR ──── S
B ────┼──────┐      │
      │      │ AND ─┘
      └──────┘────── Cout
```

---

## 3. Full Adders

A **full adder** adds three bits: A, B, and Carry-in (Cin).  
It produces Sum and Carry-out.

Truth table (8 rows):

| A | B | Cin | S | Cout |
|---|---|-----|---|------|
| 0 | 0 | 0   | 0 | 0    |
| 0 | 0 | 1   | 1 | 0    |
| 0 | 1 | 0   | 1 | 0    |
| 0 | 1 | 1   | 0 | 1    |
| 1 | 0 | 0   | 1 | 0    |
| 1 | 0 | 1   | 0 | 1    |
| 1 | 1 | 0   | 0 | 1    |
| 1 | 1 | 1   | 1 | 1    |

Equations:

- S = A ⊕ B ⊕ Cin
- Cout = (A · B) + (Cin · (A ⊕ B))

A full adder can be built from two half adders plus an OR gate.

---

## 4. Multi-Bit Adders

To add two n-bit numbers we connect n full adders in a chain (ripple-carry adder).

```
Cin0 = 0
   A0 ──▶ FA ──▶ S0
   B0 ──▶    │
             Cout0 ──▶ Cin1
   A1 ──▶ FA ──▶ S1
   B1 ──▶    │
             Cout1 ──▶ Cin2
   ...
```

**Problem:** Carry must ripple from the least-significant bit to the most-significant bit. For large n this becomes slow.

Faster designs (carry-lookahead, carry-select, etc.) exist but are more complex; they are used in real ALUs.

---

## 5. Subtractor Circuits

Subtraction can be performed by adding the two’s complement of the subtrahend.

A simple n-bit subtractor:

1. Invert all bits of B (one’s complement).
2. Add 1 (set Cin of the least-significant full adder to 1).
3. Add to A using a multi-bit adder.

Many ALUs share the same adder hardware for both addition and subtraction by controlling the invert and Cin signals.

---

## 6. Multiplexers and Demultiplexers

### Multiplexer (MUX)

A multiplexer selects one of several input lines and forwards it to a single output, controlled by select lines.

2-to-1 MUX:

```
I0 ──┐
     │ MUX ──▶ Y
I1 ──┘
     ↑
    Sel
```

Y = I0 when Sel=0, I1 when Sel=1.

4-to-1, 8-to-1, etc. are common.  
Multiplexers are fundamental building blocks for data routing inside a CPU.

### Demultiplexer (DEMUX)

The opposite: one input is routed to one of several outputs according to select lines.

---

## 7. Encoders and Decoders

### Decoder

A decoder takes an n-bit binary number and activates exactly one of 2ⁿ output lines.

Example: 2-to-4 decoder

| A1 | A0 | Y0 | Y1 | Y2 | Y3 |
|----|----|----|----|----|----|
| 0  | 0  | 1  | 0  | 0  | 0  |
| 0  | 1  | 0  | 1  | 0  | 0  |
| 1  | 0  | 0  | 0  | 1  | 0  |
| 1  | 1  | 0  | 0  | 0  | 1  |

Decoders are used for address decoding in memory systems and for instruction decoding in CPUs.

### Encoder

The reverse: 2ⁿ input lines → n-bit binary output (priority encoders handle simultaneous inputs).

---

## 8. Comparators

A comparator compares two numbers and indicates the relationship (A=B, A>B, A<B).

Simple 1-bit equality comparator is just an XNOR gate.  
Multi-bit comparators can be built from cascaded logic or by subtraction and examining the result and flags.

---

## 9. Arithmetic and Logic Circuit Design

The **Arithmetic Logic Unit (ALU)** of a CPU is a large combinational circuit that can perform addition, subtraction, logical operations (AND, OR, XOR, NOT), shifts, etc., under the control of operation-select signals.

A simplified ALU design process:

1. List the required operations.
2. Design a circuit for each operation.
3. Use a multiplexer (or equivalent control logic) to select which result is presented at the output.
4. Generate status flags (zero, carry, overflow, sign, etc.).

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| Combinational circuit | Circuit whose outputs depend only on current inputs |
| Half adder        | Adds two bits; produces sum and carry |
| Full adder        | Adds three bits (including carry-in) |
| Ripple-carry adder| Multi-bit adder formed by chaining full adders |
| Multiplexer (MUX) | Selects one of several inputs under control of select lines |
| Decoder           | Converts binary code into a one-hot output |
| Comparator        | Circuit that compares two values |

---

## Formative Exercises

### Exercise 1
Design a 1-bit full adder using only AND, OR, and XOR gates. Write the equations.

**Answer:**  
S = A ⊕ B ⊕ Cin  
Cout = (A · B) + (Cin · (A ⊕ B))

### Exercise 2
How many select lines does an 8-to-1 multiplexer need?

**Answer:**  
3 (because 2³ = 8)

### Exercise 3
A 3-to-8 decoder has inputs A2 A1 A0 = 101. Which output line is active?

**Answer:**  
Y5 (binary 5)

### Exercise 4
Explain why a ripple-carry adder becomes slow for large bit widths.

**Answer:**  
The carry signal must propagate sequentially through every bit position. The delay is proportional to the number of bits.

### Exercise 5
Show how a 2-to-1 multiplexer can implement the function F = A·B + A'·C.

**Answer:**  
Connect B to the I1 input, C to the I0 input, and A to the select line.  
When A=1, Y=B; when A=0, Y=C → Y = A·B + A'·C.

---

## Summary

- Combinational circuits compute functions of their current inputs only.
- Adders are built from half and full adders; multi-bit versions can be slow because of carry propagation.
- Multiplexers, decoders, and encoders are essential data-routing and control components.
- The same design techniques scale up to the ALU of a processor.

---

## Next Lesson

**Lesson 2.3 — Sequential Logic Circuits**  
We introduce memory elements (latches and flip-flops) so that circuits can remember past values and implement state machines.

---

*End of Lesson 2.2*
