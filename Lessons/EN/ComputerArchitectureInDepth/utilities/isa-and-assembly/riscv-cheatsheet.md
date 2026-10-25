# RISC-V RV32I Cheat Sheet (User-Level)

**Supports:** Lesson 5.2 – Assembly Language Fundamentals, Deep Dive 05

Covers the base integer instruction set (RV32I) used by most teaching simulators and the official RISC-V specifications.

---

## 1. Registers (ABI names)

| Reg  | ABI   | Description                     | Saver  |
|------|-------|---------------------------------|--------|
| x0   | zero  | Hard-wired zero                 | —      |
| x1   | ra    | Return address                  | Caller |
| x2   | sp    | Stack pointer                   | Callee |
| x3   | gp    | Global pointer                  | —      |
| x4   | tp    | Thread pointer                  | —      |
| x5–7 | t0–t2 | Temporaries                     | Caller |
| x8   | s0/fp | Saved register / frame pointer  | Callee |
| x9   | s1    | Saved register                  | Callee |
| x10–11 | a0–a1 | Arguments / return values     | Caller |
| x12–17 | a2–a7 | Function arguments            | Caller |
| x18–27 | s2–s11| Saved registers               | Callee |
| x28–31 | t3–t6 | Temporaries                   | Caller |

---

## 2. Instruction formats

| Format | Key fields                                      | Typical use          |
|--------|-------------------------------------------------|----------------------|
| R      | opcode, rd, funct3, rs1, rs2, funct7            | Register-register    |
| I      | opcode, rd, funct3, rs1, imm[11:0]              | Immediate / load     |
| S      | opcode, imm[11:5], rs2, rs1, funct3, imm[4:0]   | Store                |
| B      | opcode, imm[12\|10:5], rs2, rs1, funct3, imm[4:1\|11] | Branch      |
| U      | opcode, rd, imm[31:12]                          | LUI, AUIPC           |
| J      | opcode, rd, imm[20\|10:1\|11\|19:12]             | JAL                  |

---

## 3. Selected instructions

### Arithmetic & logic
```
add   rd, rs1, rs2      # rd = rs1 + rs2
sub   rd, rs1, rs2      # rd = rs1 - rs2
addi  rd, rs1, imm      # rd = rs1 + sign-ext(imm)
and / or / xor          # bitwise
andi / ori / xori       # immediate forms
sll / srl / sra         # shifts (logical L/R, arithmetic R)
slt / sltu              # set-less-than (signed / unsigned)
```

### Loads & stores (base + offset)
```
lb  rd, offset(rs1)     # load byte (sign-extend)
lh  rd, offset(rs1)     # load halfword (sign-extend)
lw  rd, offset(rs1)     # load word
lbu / lhu               # unsigned (zero-extend) variants
sb  rs2, offset(rs1)    # store byte
sh  rs2, offset(rs1)    # store halfword
sw  rs2, offset(rs1)    # store word
```

### Control transfer
```
beq  rs1, rs2, offset   # branch if equal
bne  rs1, rs2, offset   # branch if not equal
blt / bge / bltu / bgeu
jal  rd, offset          # jump and link (rd ← pc+4)
jalr rd, rs1, offset    # jump and link register
lui  rd, imm            # load upper immediate
auipc rd, imm           # add upper immediate to pc
```

### System
```
ecall                   # environment call (syscall / trap)
ebreak                  # breakpoint
```

---

## 4. Immediate ranges (approximate)

| Type   | Immediate bits | Signed range              |
|--------|----------------|---------------------------|
| I-type | 12             | −2048 … +2047             |
| S-type | 12             | −2048 … +2047             |
| B-type | 12 (×2)        | −4096 … +4094 (even)      |
| U-type | 20             | 0 … 0xFFFFF000 (aligned)  |
| J-type | 20 (×2)        | ≈ ±1 MiB                  |

---

## 5. Calling convention (simplified)

1. Arguments placed in `a0`–`a7`; excess arguments go on the stack.
2. Return value returned in `a0` (and `a1` if needed).
3. Caller saves `t0`–`t6` and `a0`–`a7`.
4. Callee saves `s0`–`s11`, `sp`, and `ra` (if it makes further calls).
5. Stack grows downward; `sp` must remain 16-byte aligned.

---

## 6. Quick practice

1. Which register always holds the value 0?
2. Write the instruction that adds 16 to `a0` and places the result in `t0`.
3. How do you return from a function in RISC-V assembly?
4. What is the maximum number of integer arguments that can be passed entirely in registers?

<details>
<summary>Answers</summary>

1. `x0` / `zero`
2. `addi t0, a0, 16`
3. `jalr zero, ra, 0` (or the pseudo-instruction `ret`)
4. Eight (`a0`–`a7`)

</details>
