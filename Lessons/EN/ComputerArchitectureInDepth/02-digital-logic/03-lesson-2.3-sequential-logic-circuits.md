# Lesson 2.3 — Sequential Logic Circuits

**Module:** 2 – Digital Logic and Circuit Design  
**Chapter:** 7  
**Estimated Time:** 180–210 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain the fundamental difference between combinational and sequential logic.
2. Describe the role of a clock signal and the meaning of edge-triggered behaviour.
3. Analyse the behaviour of SR latches, D latches and the four classic flip-flops (SR, D, JK, T).
4. Understand registers, shift registers and binary counters as building blocks.
5. Define setup time and hold time and explain why they constrain clock frequency.
6. Construct the state diagram and state table of a simple finite-state machine (FSM).

---

## Prerequisites

- Lessons 2.1 and 2.2 (gates and combinational circuits)
- Boolean algebra (Lesson 1.4)

---

## 1. Combinational vs. Sequential Logic

A **combinational** circuit’s outputs are a pure function of its *current* inputs.  
A **sequential** circuit’s outputs depend on both the current inputs *and* the past history of inputs. In other words, sequential circuits possess **memory**.

The memory elements are almost always built from feedback loops of combinational gates, stabilised by a clock.

```
Combinational:   Outputs = f(Inputs)
Sequential:      Outputs = f(Inputs, State)
                 State   = g(Inputs, previous State)
```

---

## 2. Clock Signals and Timing

A **clock** is a periodic square-wave signal that synchronises the entire digital system.

![Clock signal](../diagrams/11-clock-signal.png)

- **Rising edge** (positive edge): transition from 0 → 1  
- **Falling edge** (negative edge): transition from 1 → 0  
- **Period** \( T \): time between successive rising edges  
- **Frequency** \( f = 1/T \)

Most modern sequential circuits are **edge-triggered**: they sample their inputs and update their state only at a clock edge. Between edges the state is held constant. This discipline makes large systems predictable.

---

## 3. Latches

A **latch** is a level-sensitive memory element: while an enable signal is active the latch is transparent; when the enable is inactive it holds its value.

### SR Latch (Set-Reset)

The classic SR latch is formed by cross-coupling two NOR (or NAND) gates.

![SR Latch](../diagrams/09-sr-latch.png)

| S | R | Action          | Q (next) |
|---|---|-----------------|----------|
| 0 | 0 | Hold            | Q        |
| 0 | 1 | Reset           | 0        |
| 1 | 0 | Set             | 1        |
| 1 | 1 | Forbidden / metastable | —   |

The forbidden input combination (S=R=1 for NOR version) can drive the circuit into an undefined state; designers therefore avoid it.

### D Latch

By adding a little combinational logic in front of an SR latch we obtain a **D latch**. The single data input D is steered so that the forbidden combination never occurs. When the enable (or clock) is high the latch is transparent: Q follows D. When enable falls, Q freezes.

---

## 4. Flip-Flops

A **flip-flop** is an edge-triggered memory element. The most common construction is a master-slave pair of latches controlled by opposite phases of the clock, or a more sophisticated pulse-triggered or edge-detection circuit.

### D Flip-Flop (the work-horse)

![D Flip-Flop](../diagrams/10-d-flipflop.png)

On the rising edge of CLK the value present at D is transferred to Q. At all other times Q is held.

D flip-flops are the basic building block of registers, pipelines and most finite-state machines.

### Other classic flip-flops

| Type | Characteristic behaviour |
|------|--------------------------|
| SR   | Set / Reset (edge-triggered version of the latch) |
| JK   | Like SR but the “forbidden” input (J=K=1) toggles the output |
| T    | Toggle: when T=1 the output flips on every clock edge |

In contemporary design the pure D flip-flop dominates; JK and T are largely of historical or didactic interest.

---

## 5. Registers

A **register** is simply a collection of flip-flops that share a common clock and usually a common write-enable signal. An *n*-bit register can store an *n*-bit word.

Typical operations:

- Parallel load (all bits written simultaneously)
- Clear / reset (all bits forced to 0)
- Occasionally shift (see below)

Registers form the visible architectural state of a processor (general-purpose registers, program counter, status flags, etc.).

---

## 6. Shift Registers and Counters

### Shift Register

A chain of flip-flops in which the output of one is connected to the data input of the next. On each clock edge the whole bit pattern shifts left or right by one position.

Uses: serial-to-parallel conversion, sequence generation, multiplication/division by powers of two.

### Binary Counter

A register whose value is incremented (or decremented) on every clock edge. The simplest implementation is a chain of T flip-flops (or D flip-flops with appropriate feedback).  

Ripple counters are easy to build but suffer from cumulative propagation delay; synchronous counters update every bit simultaneously and are preferred for high-speed designs.

---

## 7. Setup Time and Hold Time

Real flip-flops impose timing constraints on the data input relative to the clock edge:

- **Setup time** (\( t_{su} \)): the data input must be stable *at least* this long *before* the active clock edge.
- **Hold time** (\( t_{h} \)): the data input must remain stable *at least* this long *after* the active clock edge.

Violation of either constraint can cause the flip-flop to enter a metastable state (an analogue voltage that is neither a clean 0 nor a clean 1) for an unpredictable duration. Metastability is a fundamental limit of bistable circuits and must be managed carefully in high-speed or asynchronous interfaces.

The maximum clock frequency of a synchronous design is limited by the longest combinational path between two flip-flops plus the setup time of the receiving flip-flop (the **critical path**).

---

## 8. Finite-State Machines (FSMs)

A sequential circuit whose behaviour can be described by a finite set of states, a transition function and an output function is called a **finite-state machine**.

Two classic models:

- **Moore machine** — outputs depend only on the current state  
- **Mealy machine** — outputs depend on both the current state and the current inputs

**Design steps**

1. Identify the states the system must remember.  
2. Draw a state-transition diagram.  
3. Construct a state table (present state, inputs → next state, outputs).  
4. Encode the states as binary vectors.  
5. Derive the combinational logic for the next-state and output functions.  
6. Implement with flip-flops and gates.

FSMs appear everywhere: traffic-light controllers, communication protocols, CPU control units, disk controllers, etc.

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| Sequential circuit| Circuit whose outputs depend on present inputs *and* past history |
| Clock             | Periodic signal that synchronises state changes |
| Latch             | Level-sensitive memory element |
| Flip-flop         | Edge-triggered memory element |
| Register          | Bank of flip-flops sharing a clock |
| Setup / Hold time | Timing windows that data must satisfy relative to the clock edge |
| Metastability     | Unstable intermediate voltage that can persist for an unbounded time |
| Finite-state machine | Sequential system with a finite set of discrete states |

---

## Formative Exercises

### Exercise 1
Why can a pure combinational circuit never implement a counter that remembers how many clock pulses have occurred?

**Answer**  
A combinational circuit has no memory; its outputs are determined solely by the present inputs. Counting requires the circuit to remember previous events.

### Exercise 2
Complete the characteristic table of a D flip-flop.

| D | CLK edge | Q(next) |
|---|----------|---------|
| 0 | rising   | ?       |
| 1 | rising   | ?       |
| x | none     | ?       |

**Answer**  
0 → 0, 1 → 1, x → Q (hold)

### Exercise 3
A 4-bit shift register contains 1011. After three left-shift operations (with 0 shifted in) what is its content?

**Answer**  
1000

### Exercise 4
Explain in one or two sentences why setup-time and hold-time violations are dangerous.

**Answer**  
They can drive a flip-flop into metastability, producing an undefined logic level that may propagate unpredictably through the rest of the system and cause functional failure.

### Exercise 5 (deeper)
Draw the state diagram of a simple sequence detector that outputs 1 whenever the last three input bits were 101. Use a Moore or Mealy model (state your choice).

**Answer** (sketch)  
States can be labelled by the prefix of “101” recognised so far: S0 (nothing), S1 (saw 1), S2 (saw 10), S3 (saw 101 — output 1). Transitions on 0/1 move among these states. (Full diagram left as an exercise for the reader; the important point is the systematic construction.)

---

## Summary

- Sequential logic adds memory, enabling systems that react to history.
- The clock provides a global time base; edge-triggered flip-flops make behaviour deterministic.
- Latches are level-sensitive; flip-flops are edge-triggered. The D flip-flop is the dominant building block.
- Setup and hold times are fundamental constraints that limit clock frequency and must be respected.
- Finite-state machines give a systematic way to specify and implement complex sequential behaviour.

---

## Next Lesson

**Lesson 2.4 — Digital Memory Fundamentals**  
We examine how large arrays of storage cells are organised, the difference between SRAM and DRAM, and how address and data lines interact during read and write operations.

---

*End of Lesson 2.3*
