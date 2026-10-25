# Lesson 3.3 — The Instruction Execution Cycle

**Module:** 3 – Computer Organization and Processor Architecture  
**Chapter:** 11  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Describe the classic Fetch–Decode–Execute cycle and its modern refinements.
2. Explain what happens in each major stage: instruction fetch, decode, operand fetch, execute, memory access, write-back.
3. Show how the Program Counter is updated for sequential execution and for branches.
4. Understand why conditional branches affect the flow of the cycle.
5. Relate the simple cycle to the more elaborate pipelines used in real processors.

---

## Prerequisites

- Lessons 3.1 and 3.2
- Understanding of the Program Counter and Instruction Register

---

## 1. The Fetch–Decode–Execute Cycle

At the heart of every stored-program computer is a repetitive cycle:

1. **Fetch** the next instruction from memory
2. **Decode** it to determine what must be done
3. **Execute** the required operation

In more detailed treatments the cycle is expanded into five or more stages that map cleanly onto a classic pipeline:

![Fetch–Decode–Execute cycle](../diagrams/13-fetch-decode-execute.png)

Modern processors still obey the same logical sequence; they simply overlap many instances of the cycle through pipelining and speculation.

---

## 2. Instruction Fetch

- The address of the instruction is taken from the **Program Counter (PC)**.
- The memory (or the instruction cache) is read at that address.
- The retrieved bits are placed in the **Instruction Register (IR)** (or into the first pipeline register).
- In a simple sequential processor the PC is then incremented by the instruction length so that it points to the next sequential instruction.

In a pipelined processor the fetch stage is continuously busy, and the PC is updated by a dedicated branch unit or by sequential increment logic.

---

## 3. Instruction Decoding

The Control Unit examines the opcode field of the IR and:

- Determines which operation is required
- Identifies the locations of the operands (register numbers, immediate fields, addressing-mode bits)
- Generates the control signals that will configure the data path for the subsequent stages

Decoding can be simple combinational logic (for a clean RISC ISA) or a multi-step process that involves translating a complex instruction into several internal micro-operations (common in x86).

---

## 4. Operand Retrieval

Once the processor knows which operands are needed it must obtain them:

- Register operands are read from the register file
- Immediate operands are extracted from the instruction itself (sign-extended if necessary)
- Memory operands require an address calculation followed by a memory (or cache) access

In a classic five-stage pipeline the register read occurs in the Decode stage; memory operands are obtained later in the Memory stage.

---

## 5. Instruction Execution

The **Execute** stage is where the actual computation happens:

- The ALU performs arithmetic or logical operations
- Effective addresses for loads/stores are calculated
- Branch target addresses are computed and branch conditions are evaluated

For a simple integer add the Execute stage is just an ALU operation. For a floating-point multiply or a vector instruction it may occupy many cycles or a dedicated multi-stage unit.

---

## 6. Memory Access

If the instruction is a load or a store, the Memory stage:

- Sends the calculated address to the data cache / memory hierarchy
- For a load: receives the data and prepares it for write-back
- For a store: writes the data into the cache / memory

Instructions that do not access memory (most arithmetic and logical instructions) simply pass through this stage without activity.

---

## 7. Write-Back

The final stage commits the result of the instruction:

- The result of an arithmetic operation or a load is written into the destination register
- Condition flags may be updated
- In more advanced processors this is the point at which the instruction is allowed to “retire” and its effects become permanent

Until write-back (or a later retirement stage) an instruction’s results are still speculative and can be discarded if a preceding branch was mispredicted or an exception occurs.

---

## 8. Updating the Program Counter

- **Sequential execution**: PC ← PC + instruction length  
- **Unconditional branch / jump**: PC ← target address  
- **Conditional branch**:  
  - If the condition is true → PC ← target address  
  - If the condition is false → PC ← PC + instruction length  

Because the next fetch depends on the updated PC, a branch that is resolved late in the pipeline can cause a large number of already-fetched instructions to be discarded (the **control hazard** discussed in the advanced lesson).

---

## 9. Conditional Branching and Its Consequences

Conditional branches are the most common reason the simple sequential cycle is interrupted. They introduce uncertainty:

- Until the condition is evaluated the processor does not know which instruction is truly next.
- Simple designs stall until the condition is known.
- More sophisticated designs *predict* the outcome, fetch down the predicted path, and recover if the prediction was wrong.

Branch prediction accuracy is one of the most important factors in the performance of modern processors.

---

## Key Terms

| Term                 | Definition |
|----------------------|------------|
| Fetch                | Reading the next instruction from memory using the PC |
| Decode               | Interpreting the opcode and locating operands |
| Execute              | Performing the operation in the ALU or other functional unit |
| Write-back           | Committing the result to the register file or memory |
| Instruction Register | Temporary holding place for the instruction being processed |
| Control hazard       | Pipeline disruption caused by a change in control flow |

---

## Formative Exercises

### Exercise 1
List the five classic pipeline stages and give a one-sentence description of each.

**Answer**  
IF – fetch instruction from memory; ID – decode and read registers; EX – execute operation or calculate address; MEM – access data memory if needed; WB – write result back to register file.

### Exercise 2
Why must the Program Counter be updated *before* the next instruction can be fetched?

**Answer**  
The PC supplies the address used by the fetch stage. If it still points to the current instruction, the same instruction would be fetched again.

### Exercise 3
An unconditional jump appears in the Execute stage of a five-stage pipeline. Which instructions that have already been fetched must be discarded?

**Answer**  
The instructions that were fetched from the sequential path after the jump (typically the instructions currently in IF and ID) must be flushed.

### Exercise 4 (deeper)
In a processor that performs write-back in the final pipeline stage, when do the results of an instruction become visible to subsequent instructions that read the same register?

**Answer**  
In a simple pipeline they become visible after the write-back stage completes. In a pipeline with *forwarding* (bypassing) the result can be made available as soon as it is produced by the Execute stage, even before it is written to the register file.

### Exercise 5 (deeper)
Explain why a load instruction followed immediately by an instruction that uses the loaded value creates a data hazard that cannot always be solved by forwarding alone.

**Answer**  
The loaded value is not available until the end of the Memory stage. Even with forwarding, the dependent instruction cannot read the value in its Execute stage if it is only one cycle behind the load; a one-cycle stall (or a more sophisticated schedule) is required.

---

## Summary

- Every instruction passes through a logical sequence of fetch, decode, operand access, execute, memory access and write-back.
- The Program Counter determines which instruction is next; branches and jumps modify it non-sequentially.
- The simple cycle is the conceptual foundation of the more complex pipelines and speculative mechanisms used in real processors.

---

## Next Lesson

**Lesson 3.4 — CPU Datapath and Control**  
We examine how the functional units are connected (the data path) and how the Control Unit generates the signals that orchestrate each micro-operation, contrasting single-cycle, multi-cycle and microprogrammed designs.

---

*End of Lesson 3.3*
