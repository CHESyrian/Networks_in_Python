# Final Assessment & Further Reading

**Module:** 7 – Capstone  
**Estimated Time:** 90–120 minutes (assessment)  
**Level:** Advanced  

---

## Final Assessment

Answer the following questions without referring to the lessons. Then check the answer key at the end.

### Part A — Foundations & Digital Logic

**A1.** Convert `0x1A3` to binary and to decimal.  
**A2.** Represent −17 in 8-bit two’s complement.  
**A3.** Why are NAND and NOR called universal gates?  
**A4.** What is the difference between a latch and a flip-flop?  
**A5.** State De Morgan’s two theorems.

### Part B — Processor Architecture

**B1.** What is the Von Neumann bottleneck?  
**B2.** List the five classic pipeline stages and give a one-sentence description of each.  
**B3.** Name the three classic pipeline hazards and one mitigation for each.  
**B4.** What is the essential difference between a CISC ISA and a RISC ISA?  
**B5.** Why does a load-use hazard often require a pipeline stall even when forwarding is present?

### Part C — Memory Hierarchy

**C1.** Define temporal locality and spatial locality.  
**C2.** A direct-mapped cache has 512 lines of 64 bytes. How many bits are needed for the offset and for the index (32-bit addresses)?  
**C3.** What is the difference between a compulsory miss, a capacity miss and a conflict miss?  
**C4.** Explain the purpose of a TLB.  
**C5.** What is the difference between write-through and write-back caches?

### Part D — Low-Level Software & OS

**D1.** Outline the steps from C source to a runnable ELF executable.  
**D2.** In the System V AMD64 ABI, which six registers carry the first six integer/pointer arguments?  
**D3.** What is the essential difference between a process and a thread?  
**D4.** Why must a transition from user mode to kernel mode occur through a controlled mechanism (system call or exception)?  
**D5.** Name three mitigations that make classic stack-smashing attacks harder.

### Part E — Integration & Performance

**E1.** State Amdahl’s Law and explain its practical consequence.  
**E2.** A program is slow. `perf` shows high cache-miss rates in a single hot loop that traverses a large linked list. Which layers are implicated and what remedies would you consider?  
**E3.** Walk through the major hardware and software steps that occur when a user process calls `read()` on a file that is not currently in the page cache.  
**E4.** Why is “defence in depth” a sound principle for architectural security?  
**E5.** List, from lowest to highest, the main abstraction layers of a modern computer system.

---

## Answer Key

### Part A
**A1.** `0x1A3` = `0001 1010 0011`₂ = 419₁₀  
**A2.** +17 = `0001 0001` → invert `1110 1110` → +1 → `1110 1111`  
**A3.** Any Boolean function can be implemented using only NAND gates, or only NOR gates.  
**A4.** A latch is level-sensitive; a flip-flop is edge-triggered.  
**A5.** (A·B)' = A'+B' and (A+B)' = A'·B'

### Part B
**B1.** The shared pathway for instructions and data that limits bandwidth in a pure Von Neumann design.  
**B2.** IF – fetch instruction; ID – decode & read registers; EX – execute / calculate address; MEM – data-memory access; WB – write result to register file.  
**B3.** Structural (separate I/D caches or multi-porting); Data (forwarding + stalls); Control (branch prediction + flush).  
**B4.** CISC emphasises complex, variable-length instructions and rich addressing modes; RISC emphasises simple, fixed-length instructions and a load/store architecture.  
**B5.** The loaded data is not available until the end of the MEM stage; the dependent instruction would already need it in EX.

### Part C
**C1.** Temporal – recently accessed items are likely to be accessed again soon. Spatial – items near a recently accessed item are likely to be accessed soon.  
**C2.** Offset = 6 bits; Index = 9 bits.  
**C3.** Compulsory – first reference; Capacity – working set larger than cache; Conflict – too many blocks map to the same set/line.  
**C4.** It caches recent virtual-to-physical translations so that most memory accesses avoid a full page-table walk.  
**C5.** Write-through updates lower levels on every store; write-back updates lower levels only when a dirty line is evicted.

### Part D
**D1.** Preprocess → compile → assemble → link (static or dynamic).  
**D2.** %rdi, %rsi, %rdx, %rcx, %r8, %r9.  
**D3.** Processes have separate address spaces; threads of the same process share an address space.  
**D4.** To raise privilege safely, switch to a kernel stack, and enter a known, audited entry point.  
**D5.** NX/W^X, ASLR, stack canaries (and many others).

### Part E
**E1.** Speedup ≤ 1 / (S + (1−S)/N). Even infinite processors cannot overcome a large serial fraction.  
**E2.** Memory hierarchy (poor spatial locality). Remedies: change to a more compact data structure, improve layout, block the computation, reduce working set.  
**E3.** Library → syscall → VFS → file system → block layer → driver → DMA/interrupt → page cache → copy/map to user buffer → return.  
**E4.** No single mitigation is perfect; multiple independent layers force an attacker to defeat several mechanisms simultaneously.  
**E5.** Transistors → digital logic → microarchitecture → ISA → operating system → libraries / languages → applications.

---

## Suggested Further Reading

### Classic Textbooks
- Patterson & Hennessy — *Computer Organization and Design* (the “hardware/software interface” book)
- Hennessy & Patterson — *Computer Architecture: A Quantitative Approach*
- Tanenbaum & Bos — *Modern Operating Systems*
- Bryant & O’Hallaron — *Computer Systems: A Programmer’s Perspective* (CSAPP)

### Deeper Architecture
- Shen & Lipasti — *Modern Processor Design*
- Papers on branch prediction, out-of-order execution and cache coherence (ISCA, MICRO, ASPLOS)

### Operating Systems & Linux
- Bovet & Cesati — *Understanding the Linux Kernel* (older but still insightful)
- *Linux Device Drivers* (Corbet, Rubini, Kroah-Hartman) — for driver model concepts
- Kernel documentation (`Documentation/` inside the source tree)

### Security
- “Smashing the Stack for Fun and Profit” (historic)
- Papers on Spectre/Meltdown and subsequent side-channel work
- Intel / ARM architectural manuals on security features

### Practice
- Compiler Explorer (godbolt.org)
- `perf`, `strace`, `gdb`, `objdump`, `readelf`
- QEMU or a spare machine for safe experimentation with kernels and low-level code

---

## Closing Note

You now possess a coherent, bottom-up mental model that stretches from transistors and Boolean algebra to pipelines, caches, virtual memory, system calls and security mechanisms. This model is the foundation for further study in computer architecture, operating systems, compilers, security and high-performance computing.

The best way to keep the knowledge alive is to use it: read the assembly your compilers produce, profile real programs, examine kernel traces, and ask at every layer “why is this design the way it is?”

---

*End of the Computer Architecture & Digital Systems Curriculum*
