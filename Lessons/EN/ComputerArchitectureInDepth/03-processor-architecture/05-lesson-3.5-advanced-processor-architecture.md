# Lesson 3.5 — Advanced Processor Architecture

**Module:** 3 – Computer Organization and Processor Architecture  
**Chapter:** 13  
**Estimated Time:** 210–240 minutes  
**Level:** Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain the principle of instruction pipelining and draw a classic 5-stage pipeline.
2. Identify the three major classes of pipeline hazards (structural, data, control) and the techniques used to mitigate them.
3. Describe forwarding (bypassing) and stalling.
4. Explain the purpose and basic ideas of branch prediction.
5. Outline the concepts of superscalar execution, out-of-order execution and SIMD/vector processing.
6. Appreciate why real processor performance is limited by a combination of pipeline efficiency, memory hierarchy and instruction-level parallelism.

---

## Prerequisites

- Lessons 3.1–3.4
- Solid understanding of the basic fetch–decode–execute cycle

---

## 1. Instruction Pipelining

**Pipelining** overlaps the execution of successive instructions. While one instruction is in the Execute stage, an earlier instruction can be in Write-back and a later instruction can be in Fetch.

![Classic 5-stage pipeline](../diagrams/14-pipeline-5stage.png)

The ideal speedup equals the number of stages, provided that:

- The stages are perfectly balanced
- There are no hazards
- The pipeline can be kept full

In practice none of these ideal conditions hold, but pipelining still yields large gains over a multi-cycle non-pipelined design.

---

## 2. Pipeline Stages (revisited)

A classic five-stage RISC pipeline:

| Stage | Name | Principal activity |
|-------|------|--------------------|
| IF    | Instruction Fetch | Read instruction from memory / I-cache; update PC |
| ID    | Instruction Decode | Decode opcode; read register file |
| EX    | Execute | ALU operation or effective-address calculation |
| MEM   | Memory | Access data cache / memory if load or store |
| WB    | Write-Back | Write result into register file |

Each stage is separated by a pipeline register that captures the intermediate results and control information needed by later stages.

---

## 3. Structural Hazards

A **structural hazard** occurs when two instructions need the same hardware resource at the same time.

Classic example: a single memory port cannot simultaneously serve an instruction fetch and a data load/store.

Solutions:

- Separate instruction and data caches (Harvard-style at the L1 level)
- Multi-ported memories or register files
- Instruction buffers / queues that decouple fetch from later stages

---

## 4. Data Hazards

A **data hazard** arises when an instruction depends on the result of a preceding instruction that has not yet written its result back to the register file.

Three sub-types:

- **RAW** (Read After Write) — true dependence; the most common
- **WAR** (Write After Read) — anti-dependence
- **WAW** (Write After Write) — output dependence

WAR and WAW hazards become important in out-of-order and multi-issue designs; they are largely eliminated by register renaming.

---

## 5. Control Hazards

A **control hazard** is caused by a change in the flow of control (branch, jump, exception). Until the branch is resolved the processor does not know which instruction to fetch next.

---

## 6. Forwarding and Stalling

**Forwarding (bypassing)** sends a result from the output of one pipeline stage directly to the input of an earlier stage that needs it, without waiting for write-back.

Example: an ALU result produced in EX can be forwarded to the ALU input of the next instruction that is currently in EX.

When forwarding is insufficient (classic load-use hazard) the pipeline must **stall**: insert a bubble (a no-op) for one or more cycles until the data becomes available.

---

## 7. Branch Prediction

Because branches are frequent, simply stalling until the branch outcome is known wastes many cycles. **Branch predictors** guess the outcome (and often the target address) so that the pipeline can keep fetching.

Simple predictors:

- Always taken / always not-taken
- 1-bit or 2-bit saturating counters per branch

More sophisticated predictors:

- Two-level adaptive predictors
- Tournament predictors
- Neural and perceptron predictors
- Indirect-branch and return-address stack predictors

A misprediction requires the pipeline to be flushed and restarted from the correct target; the penalty can be 10–20+ cycles on a deep pipeline. High prediction accuracy is therefore critical.

---

## 8. Superscalar Execution

A **superscalar** processor can fetch, decode and execute more than one instruction per cycle. It contains multiple execution units and a wider fetch/decode front-end.

The limiting factor becomes the amount of **instruction-level parallelism (ILP)** present in the program and the ability of the hardware to find and schedule independent instructions.

---

## 9. Out-of-Order Execution

In an **out-of-order** design instructions are allowed to execute as soon as their operands are ready, even if earlier instructions in program order are still waiting.

Key mechanisms:

- **Register renaming** — eliminates WAR and WAW hazards
- **Issue queues / reservation stations** — hold instructions until their operands arrive
- **Reorder buffer** — ensures that instructions *retire* (update architectural state) in program order, preserving precise exceptions

Out-of-order execution extracts more ILP at the cost of substantial hardware complexity and energy.

---

## 10. SIMD and Vector Processing

**SIMD** (Single Instruction, Multiple Data) and vector architectures apply the same operation to many data elements simultaneously.

- x86 SSE/AVX, ARM NEON/SVE, RISC-V Vector Extension
- Useful for media processing, scientific computing, machine learning, cryptography

These extensions increase the amount of *data-level* parallelism the processor can exploit, complementing the instruction-level parallelism sought by superscalar and out-of-order techniques.

---

## Key Terms

| Term                 | Definition |
|----------------------|------------|
| Pipeline             | Overlapped execution of successive instructions |
| Structural hazard    | Resource conflict between two stages |
| Data hazard          | Dependence on a result that is not yet available |
| Control hazard       | Uncertainty about which instruction to fetch next |
| Forwarding           | Bypassing a result to an earlier pipeline stage |
| Stall / bubble       | Forced idle cycle inserted to resolve a hazard |
| Branch prediction    | Speculative guess of branch outcome / target |
| Superscalar          | Ability to issue more than one instruction per cycle |
| Out-of-order         | Execution of instructions in data-flow order rather than program order |
| SIMD / Vector        | Parallel operation on multiple data elements |

---

## Formative Exercises

### Exercise 1
Why does a load followed immediately by an instruction that uses the loaded value usually require a stall even when forwarding is present?

**Answer**  
The data is not available until the end of the MEM stage. Forwarding can deliver it to the next instruction only after that point; if the dependent instruction is already in EX it is too late and a one-cycle stall is needed.

### Exercise 2
Name the three classic pipeline hazards and give one concrete example of each.

**Answer**  
Structural – instruction fetch and data access competing for a single memory port.  
Data – an add whose result is used by the immediately following instruction.  
Control – a conditional branch whose outcome is not yet known.

### Exercise 3
What problem does register renaming solve?

**Answer**  
It removes false dependencies (WAR and WAW), allowing the processor to execute more instructions out of order.

### Exercise 4 (deeper)
A processor has a 15-stage pipeline and a branch misprediction penalty equal to the full pipeline depth. If 20 % of instructions are branches and the predictor is 90 % accurate, roughly what fraction of all cycles is spent recovering from mispredictions? (Assume one instruction per cycle and ignore other hazards.)

**Answer**  
Fraction of instructions that are mispredicted branches = 0.20 × 0.10 = 0.02.  
Each costs 15 cycles → 0.02 × 15 = 0.30, i.e. about 30 % of cycles are lost to misprediction recovery. (This is why high prediction accuracy is vital.)

### Exercise 5 (deeper)
Why do modern high-performance cores combine both out-of-order superscalar execution *and* SIMD/vector units?

**Answer**  
Out-of-order superscalar techniques extract instruction-level parallelism from irregular scalar code. SIMD/vector units extract data-level parallelism from regular loops over arrays. The two forms of parallelism are complementary; both are needed to approach the peak performance of the silicon.

---

## Summary

- Pipelining is the foundational technique for overlapping instruction execution.
- Hazards (structural, data, control) limit ideal pipeline speedup; forwarding, stalling, and branch prediction are the classic remedies.
- Superscalar and out-of-order execution push instruction-level parallelism further, at the cost of complexity.
- SIMD/vector extensions add data-level parallelism.
- Real processor performance is the product of all these techniques working together with a capable memory hierarchy.

---

## Checkpoint 3 — Processor Architecture

Before moving to the memory hierarchy, make sure you can:

1. Describe the major blocks of a CPU and the role of the ISA.  
2. Walk an instruction through the fetch–decode–execute stages.  
3. Explain the difference between single-cycle, multi-cycle and pipelined designs.  
4. Identify pipeline hazards and the basic techniques that mitigate them.  
5. Give a high-level account of superscalar, out-of-order and SIMD execution.

---

## Next Module

**Module 4 — Memory Hierarchy and Storage**  
We examine why a single flat memory is insufficient, how caches and virtual memory work, and how secondary storage and I/O fit into the system.

---

*End of Lesson 3.5*
