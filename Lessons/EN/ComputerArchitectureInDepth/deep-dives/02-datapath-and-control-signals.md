# Deep Dive — Concrete Datapath & Control Signals

**Companion to Lesson 3.4**  
**Estimated additional time:** 90–120 minutes  

---

## Goal

Build a concrete mental model of a simple single-cycle datapath and the exact control signals required for a handful of instructions.

---

## 1. The Minimal Datapath We Will Use

![Simplified datapath](../diagrams/28-simple-datapath.png)

Main blocks:

- **PC** – holds the address of the current instruction  
- **Instruction Memory** – read-only memory addressed by the PC  
- **Register File** – 32 registers, 2 read ports, 1 write port  
- **ALU** – performs add, sub, and, or, etc.  
- **Data Memory** – for loads and stores  
- **Multiplexers** – select among alternative sources for ALU inputs, memory address, write-back data, and next PC  

---

## 2. Key Control Signals

| Signal        | Meaning when asserted / value |
|---------------|-------------------------------|
| `RegWrite`    | Write enable for the register file |
| `ALUSrc`      | 0 = second ALU input from register file; 1 = from sign-extended immediate |
| `ALUOp`       | Selects the ALU operation (add, sub, and, or, …) |
| `MemRead`     | Enable read from data memory |
| `MemWrite`    | Enable write to data memory |
| `MemtoReg`    | 0 = write ALU result to register; 1 = write memory data to register |
| `Branch`      | Combined with ALU zero flag to decide whether to take a branch |
| `Jump`        | Force next PC to the jump target |

---

## 3. Control-Signal Table for Five Instructions

Assume a simple MIPS-like encoding for clarity.

| Instruction       | RegWrite | ALUSrc | ALUOp | MemRead | MemWrite | MemtoReg | Branch | Jump |
|-------------------|----------|--------|-------|---------|----------|----------|--------|------|
| `add  rd, rs, rt` | 1        | 0      | add   | 0       | 0        | 0        | 0      | 0    |
| `addi rt, rs, imm`| 1        | 1      | add   | 0       | 0        | 0        | 0      | 0    |
| `lw   rt, offset(rs)` | 1    | 1      | add   | 1       | 0        | 1        | 0      | 0    |
| `sw   rt, offset(rs)` | 0    | 1      | add   | 0       | 1        | X        | 0      | 0    |
| `beq  rs, rt, label` | 0    | 0      | sub   | 0       | 0        | X        | 1      | 0    |

(X = don’t care)

---

## 4. Walk-Through: `lw rt, offset(rs)`

1. **Fetch** – PC addresses Instruction Memory; instruction bits become available.  
2. **Decode** – `rs` and `rt` fields select register-file ports; immediate is sign-extended.  
3. **Address calculation** – ALUSrc = 1, ALUOp = add → ALU computes `Reg[rs] + offset`.  
4. **Memory read** – MemRead = 1; data memory returns the word at that address.  
5. **Write-back** – MemtoReg = 1, RegWrite = 1 → the loaded word is written into `Reg[rt]`.  
6. **PC update** – ordinary PC+4 (no branch/jump).

---

## 5. Walk-Through: `beq rs, rt, label`

1. Both registers are read.  
2. ALUSrc = 0, ALUOp = sub → ALU computes `Reg[rs] − Reg[rt]` and sets the Zero flag.  
3. If Zero = 1 **and** Branch = 1, the next PC becomes PC + 4 + (sign-extended offset << 2).  
4. Otherwise next PC is simply PC + 4.  
5. No register or memory write occurs.

---

## 6. Why Single-Cycle Is Only a Teaching Tool

- The clock period must accommodate the *longest* path (usually Instruction Memory → Register File → ALU → Data Memory → Register File).  
- Most instructions finish much earlier and leave hardware idle.  
- Real processors therefore use multi-cycle or, far more often, **pipelined** designs (Lesson 3.5).

---

## 7. From Single-Cycle to Multi-Cycle (brief)

In a multi-cycle design the same hardware units are used in different cycles:

| Cycle | Action (example load)        |
|-------|------------------------------|
| 1     | Instruction fetch            |
| 2     | Decode / register read       |
| 3     | ALU address calculation      |
| 4     | Memory read                  |
| 5     | Register write-back          |

Control becomes a finite-state machine that asserts the proper subset of signals in each state.

---

## Exercises

1. Fill in the control-signal row for a hypothetical `and rd, rs, rt`.  
2. Explain why `sw` has `RegWrite = 0` and why `MemtoReg` is a don’t-care.  
3. In the single-cycle datapath, can we perform a load and an ALU operation that writes a register in the same clock cycle? Why or why not?

**Answers**  
1. RegWrite=1, ALUSrc=0, ALUOp=and, MemRead=0, MemWrite=0, MemtoReg=0, Branch=0, Jump=0.  
2. Store does not write a register; the value of MemtoReg is never used because RegWrite is false.  
3. No — the single-cycle design has only one write port on the register file and the load’s data arrives only at the end of the long cycle; a second independent ALU write would require extra ports and paths not present in the minimal design.

---

*End of Deep Dive – Datapath & Control Signals*
