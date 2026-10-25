# Lesson 3.1 — Computer Organization

**Module:** 3 – Computer Organization and Processor Architecture  
**Chapter:** 9  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Identify the major functional blocks of a CPU and describe the role of each.
2. Explain what the Arithmetic Logic Unit (ALU) and the Control Unit do.
3. List the most important registers and state their purposes (especially PC and IR).
4. Describe how data paths and control signals cooperate to execute instructions.
5. Sketch a simple bus organisation connecting CPU, memory and I/O.

---

## Prerequisites

- Module 1 and Module 2 completed
- Comfortable with registers (flip-flops) and combinational logic (ALU building blocks)

---

## 1. The Central Processing Unit (CPU)

The **CPU** is the engine that fetches instructions, decodes them, and performs the operations they request. At the level of computer organisation we treat the CPU as a collection of cooperating functional units rather than as individual gates.

The classic organisation comprises:

- Arithmetic Logic Unit (ALU)
- Control Unit
- A set of registers (including the Program Counter and Instruction Register)
- Internal data paths and control-signal distribution
- Interfaces to the system bus (or buses)

---

## 2. The Arithmetic Logic Unit (ALU)

The **ALU** is a purely combinational circuit (or a small sequential circuit for multi-cycle operations such as multiply/divide) that performs:

- Integer arithmetic: add, subtract, and sometimes multiply/divide
- Logical operations: AND, OR, XOR, NOT, shifts and rotates
- Comparison operations that set condition flags

Typical ALU control inputs select which operation is performed; the data inputs are the two operands; the outputs are the result and a set of status flags (Zero, Carry, Overflow, Sign, etc.).

In a modern processor the “ALU” may actually be several specialised execution units (integer ALU, floating-point unit, SIMD unit, branch unit, \ldots) working in parallel.

---

## 3. The Control Unit

The **Control Unit** is responsible for:

1. Fetching the next instruction (using the Program Counter)
2. Decoding the instruction (determining the required operation and the locations of the operands)
3. Generating the precise sequence of control signals that steer data through the data path and activate the appropriate functional units
4. Handling exceptions and interrupts

Control units are realised in two classic styles (examined more deeply in Lesson 3.4):

- **Hardwired** — a finite-state machine or combinatorial logic that directly produces control signals
- **Microprogrammed** — a small sequencer that interprets a microprogram stored in a control store

---

## 4. CPU Registers

Registers are the fastest storage locations in the system. They are built from flip-flops and sit inside the CPU.

Important architectural registers:

| Register              | Purpose |
|-----------------------|---------|
| **Program Counter (PC)** | Holds the address of the next instruction to be fetched |
| **Instruction Register (IR)** | Holds the instruction currently being executed |
| General-purpose registers | Hold operands and intermediate results (e.g. R0–R31, or RAX, RBX, \ldots) |
| Status / Flags register | Holds condition codes (Z, C, V, N, \ldots) |
| Stack Pointer (SP)    | Points to the top of the current stack |
| Frame / Base Pointer  | Used for stack-frame addressing |

The precise set of registers and their names is defined by the Instruction Set Architecture (ISA).

---

## 5. The Program Counter (PC)

The PC is the register that makes a stored-program computer able to execute a sequence of instructions automatically.

- After an ordinary instruction the PC is incremented by the instruction length (or by a fixed amount in a RISC design).
- After a branch or jump the PC is loaded with a new target address.
- After an interrupt or exception the PC is saved and then loaded with the address of the handler.

Because every instruction ultimately affects or is affected by the PC, the PC is the most critical piece of architectural state for control flow.

---

## 6. The Instruction Register (IR)

Once an instruction has been fetched from memory it is placed in the **Instruction Register**. The Control Unit examines the bit fields of the IR (opcode, register specifiers, immediate values, \ldots) to decide what to do next.

In pipelined processors there may be several pipeline registers that effectively act as successive instruction registers, one for each pipeline stage.

---

## 7. Data Paths and Control Signals

The **data path** is the collection of functional units (ALU, register file, multiplexers, buses) that actually move and transform data.

**Control signals** are the binary lines that tell each multiplexer which input to select, tell the ALU which operation to perform, tell the register file which registers to read or write, tell memory whether a read or write is required, etc.

A single instruction is executed by a carefully timed sequence of control-signal assertions. Designing that sequence is the heart of control-unit design.

---

## 8. Buses and Interconnections

A **bus** is a shared set of wires that can be used by multiple components, one at a time (or with more sophisticated arbitration).

Classic single-bus organisation:

```
CPU  ←→  System Bus  ←→  Memory
              ↕
             I/O
```

Modern systems usually contain several specialised buses or interconnects (front-side bus, memory bus, PCIe, on-chip networks, \ldots). The essential idea remains: a communication medium that carries addresses, data and control information between the major components.

---

## Key Terms

| Term               | Definition |
|--------------------|------------|
| ALU                | Combinational (or lightly sequential) unit that performs arithmetic and logical operations |
| Control Unit       | Sequencer that generates the control signals for each instruction |
| Program Counter    | Register holding the address of the next instruction |
| Instruction Register | Register holding the instruction currently being decoded/executed |
| Data path          | Collection of functional units and interconnect that process data |
| Control signals    | Binary signals that configure the data path for a particular micro-operation |
| Bus                | Shared communication pathway for addresses, data and control |

---

## Formative Exercises

### Exercise 1
Why is the Program Counter indispensable in a stored-program computer?

**Answer**  
It supplies the address of the next instruction to be fetched, allowing the machine to execute a program autonomously without external intervention for every instruction.

### Exercise 2
Name three pieces of information that a Control Unit typically extracts from the Instruction Register.

**Answer**  
Opcode (what operation), register identifiers (source and destination), immediate/offset values (or addressing-mode bits).

### Exercise 3
A simple CPU has a single shared bus connecting the register file, the ALU and the memory interface. Why can only one transfer occur on that bus in any given cycle?

**Answer**  
A shared bus can carry only one value at a time; simultaneous drivers would conflict. Arbitration or careful sequencing is required.

### Exercise 4 (deeper)
In a modern out-of-order superscalar processor the architectural registers visible to the programmer are mapped onto a larger set of physical registers. What problem does this renaming solve?

**Answer**  
It eliminates false dependencies (write-after-read and write-after-write hazards) that would otherwise serialise independent instructions, allowing more instruction-level parallelism to be exploited.

### Exercise 5 (deeper)
Sketch a minimal data-path that can execute the instruction `ADD R1, R2, R3` (R1 ← R2 + R3). Indicate the necessary multiplexers and control signals at a high level.

**Answer**  
Register file must be able to read two source registers and write one destination register in the same cycle (or in consecutive cycles). The two read ports feed the ALU inputs; the ALU output returns to the write port of the register file. Control signals select the register numbers and the ALU operation “ADD”.

---

## Summary

- The CPU consists of an ALU, a Control Unit, registers, and the interconnect that joins them.
- The Program Counter and Instruction Register are central to the fetch–decode–execute cycle.
- Control signals orchestrate the movement of data through the data path.
- Buses provide the communication medium between CPU, memory and I/O.

---

## Next Lesson

**Lesson 3.2 — Instruction Set Architecture (ISA)**  
We examine the contract between hardware and software: the set of instructions a processor can execute, their formats, addressing modes, and the classic RISC versus CISC design styles.

---

*End of Lesson 3.1*
