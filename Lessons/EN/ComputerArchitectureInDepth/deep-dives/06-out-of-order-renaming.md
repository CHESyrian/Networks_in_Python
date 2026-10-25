# Deep Dive — Out-of-Order Execution & Register Renaming

**Companion to Lesson 3.5**  
**Estimated additional time:** 90–120 minutes  

---

## Goal

Understand, with a concrete three-instruction example, how register renaming removes false dependencies and how an out-of-order core can execute instructions as soon as their true data operands are ready.

---

## 1. The Problem – False Dependencies

Consider this sequence (assembly-like):

```
(1)  R1 ← R2 + R3
(2)  R4 ← R1 + R5          // true dependence on (1)
(3)  R1 ← R6 + R7          // writes R1 again
(4)  R8 ← R1 + R9          // true dependence on (3)
```

Instruction (3) writes the same architectural register that (1) wrote.  
Instruction (2) must wait for (1), but (4) must wait for (3).  

There is **no true data dependence** between (1) and (3); they only share a register name. This is a **Write-After-Write (WAW)** hazard. There is also a **Write-After-Read (WAR)** hazard if (3) could overwrite R1 before (2) has read it.

In an in-order pipeline these hazards force stalls. In an out-of-order core we eliminate them by **renaming**.

---

## 2. Register Renaming Idea

The processor keeps a large set of **physical registers**. Architectural register names (R1, R2, …) are mapped onto physical registers by a **rename table** (also called register alias table, RAT).

Every time an instruction writes an architectural register it is assigned a **fresh physical register**. Subsequent readers of that architectural register are redirected to the new physical register.

---

## 3. Concrete Renaming Example

Assume physical registers P0 … P15 and the following initial mapping:

| Architectural | Physical |
|---------------|----------|
| R1            | P10      |
| R2            | P11      |
| R3            | P12      |
| R4            | P13      |
| R5            | P14      |
| R6            | P15      |
| R7            | P0       |
| R8            | P1       |
| R9            | P2       |

Now the four instructions are renamed:

| Instr | Original              | After renaming              | New mapping for destination |
|-------|-----------------------|-----------------------------|-----------------------------|
| (1)   | R1 ← R2 + R3          | P3 ← P11 + P12              | R1 → P3                     |
| (2)   | R4 ← R1 + R5          | P4 ← P3  + P14              | R4 → P4                     |
| (3)   | R1 ← R6 + R7          | P5 ← P15 + P0               | R1 → P5                     |
| (4)   | R8 ← R1 + R9          | P6 ← P5  + P2               | R8 → P6                     |

Notice:

- Instruction (2) correctly reads the result of (1) because it uses P3.  
- Instruction (3) writes a completely different physical register (P5).  
- Instruction (4) reads P5, the value produced by (3).  
- The WAW and WAR hazards on architectural R1 have disappeared.

---

## 4. Execution Order

Once renamed, instructions can be sent to **reservation stations** (or an issue queue). An instruction issues to an execution unit when:

- All its physical source operands are ready (their producing instructions have completed), and  
- An appropriate execution unit is free.

Possible execution order for the example:

1. (1) and (3) have no dependence on each other → they can execute in parallel.  
2. (2) waits only for (1).  
3. (4) waits only for (3).

The processor may therefore finish (3) before (2), even though (3) appears later in program order.

---

## 5. Reorder Buffer (ROB) & In-Order Retirement

To preserve the illusion of sequential execution (precise exceptions, correct architectural state), results are written into a **Reorder Buffer** in program order.  

An instruction **retires** (commits its result to the architectural register file / memory) only when it reaches the head of the ROB and has completed. If an exception occurs, all younger instructions are discarded and the architectural state is exactly as it was before the excepting instruction.

---

## 6. Summary of the Pipeline Stages (modern OoO)

1. **Fetch / Decode**  
2. **Rename** – allocate physical registers, update rename table  
3. **Dispatch** – place into reservation stations / issue queue + ROB  
4. **Issue** – when operands ready, send to execution unit  
5. **Execute**  
6. **Write-back** – result available for forwarding; mark ROB entry complete  
7. **Retire / Commit** – update architectural state in program order  

---

## Exercises

1. Why does renaming eliminate WAR and WAW hazards but not RAW hazards?  
2. In the example, can instruction (4) ever execute before instruction (1)?  
3. What happens to the rename table when an instruction retires?

**Answers**  
1. RAW is a *true* data dependence; the consumer genuinely needs the value the producer will write. Renaming cannot remove that requirement.  
2. No — (4) depends on (3), and (3) is independent of (1), but (4) still has no dependence on (1). Wait: (4) does not depend on (1), so yes, (4) could execute before (1) finishes, provided (3) has already finished.  
3. The physical register that previously held the old value of the architectural register can be returned to the free list (once no remaining readers exist); the rename table already points at the new physical register.

---

*End of Deep Dive – Out-of-Order Execution & Register Renaming*
