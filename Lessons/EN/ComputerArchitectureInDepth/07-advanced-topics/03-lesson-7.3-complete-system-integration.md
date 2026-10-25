# Lesson 7.3 — Complete Computer System Integration

**Module:** 7 – Advanced Topics and System Integration  
**Chapter:** 28  
**Estimated Time:** 120–150 minutes  
**Level:** Advanced (capstone)  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Trace a program from source code through compilation, linking, loading and execution.
2. Describe the interactions among CPU, caches, TLB, DRAM and secondary storage while a program runs.
3. Explain the continuous role of the operating system (scheduling, virtual memory, system calls, interrupts).
4. Perform a mental end-to-end analysis of a simple running program.
5. Apply the concepts of the whole course to systematic troubleshooting and performance diagnosis.

---

## Prerequisites

- All previous modules

---

## 1. From Source Code to Machine Instructions

![End-to-end flow](../diagrams/26-end-to-end.png)

1. Programmer writes source (C, C++, Rust, \ldots).
2. Preprocessor expands headers and macros.
3. Compiler translates to assembly or directly to object code, performing optimisations.
4. Assembler produces a relocatable object file.
5. Linker resolves symbols, applies relocations, and emits an ELF executable (static or dynamically linked).

At this point the program exists as a file on secondary storage.

---

## 2. From Machine Instructions to CPU Operations

When the program is started:

1. The shell (or another process) calls `execve`.
2. The kernel’s loader maps the ELF segments into the new address space, sets up the initial stack, and transfers control to the entry point.
3. The dynamic linker (if needed) maps shared libraries and resolves remaining symbols.
4. The CPU begins fetching instructions through the instruction cache and the pipeline.
5. Each instruction is decoded, its operands are read from registers or memory, the operation is performed, and results are written back.

The architectural state (registers, memory) evolves exactly as the ISA and the ABI prescribe.

---

## 3. CPU, Cache, RAM and Storage Interaction

While the program runs:

- Instruction and data references that hit in L1/L2/L3 are satisfied quickly.
- Misses travel to DRAM; the memory controller returns cache lines.
- TLB misses trigger page-table walks; page faults may bring pages from secondary storage or allocate zero-filled frames.
- File I/O or memory-mapped access ultimately reaches a block device or a network stack, involving interrupts, DMA and the file-system cache.

The memory hierarchy and the I/O subsystem are in continuous service of the instruction stream.

---

## 4. The Role of the Operating System During Execution

The OS is never idle:

- The scheduler decides which thread runs on which core and for how long.
- System calls transfer control into the kernel for I/O, memory allocation, process creation, etc.
- Interrupts from devices and the timer preempt the running thread.
- Virtual-memory machinery silently services page faults and maintains the illusion of a large private address space.
- Resource limits, security checks and accounting are enforced on every relevant operation.

User code and kernel code alternate many times per second on a typical interactive system.

---

## 5. Interrupts, I/O and Device Communication

A disk completion or a network packet arrival:

1. Raises a hardware interrupt.
2. The processor saves state and enters the kernel.
3. The driver claims the interrupt, processes the event (often with DMA already finished), and wakes any waiting threads.
4. The scheduler may choose a newly woken thread to run next.
5. Control eventually returns to user space, where a blocking system call completes.

The same pattern, at different time scales, applies to almost all device interaction.

---

## 6. End-to-End Analysis of a Running Program

A useful mental checklist when examining any program:

| Layer | Questions |
|-------|-----------|
| Algorithm / source | Is the asymptotic complexity reasonable? Are there obvious algorithmic bottlenecks? |
| Compiler / ISA | What code did the compiler generate? Are there unnecessary loads/stores or missed optimisations? |
| Pipeline / microarchitecture | Are there data or control hazards? Is IPC low because of misses or mispredictions? |
| Memory hierarchy | What is the working set? Are there capacity or conflict misses? False sharing? |
| Operating system | Is the program blocked on I/O or locks? Is it being preempted excessively? Are page faults frequent? |
| Hardware | Are we thermal- or power-throttled? Is memory bandwidth saturated? Are devices the limit? |

Walking a concrete problem through these layers almost always reveals where the time or the energy is going.

---

## 7. System-Level Troubleshooting and Performance Analysis

Practical workflow:

1. **Observe** — `top`, `perf top`, `vmstat`, `iostat`, application logs.
2. **Localise** — is the bottleneck CPU, memory, disk, network, or lock contention?
3. **Profile** — `perf record` / flame graphs, `strace`, language-specific profilers.
4. **Hypothesise** — use the mental model built in this course.
5. **Experiment** — change one variable (algorithm, data layout, compiler flags, system configuration) and re-measure.
6. **Verify** — confirm that the change improved the metric of interest and did not merely shift the bottleneck.

The architectural knowledge you now possess turns this process from guesswork into systematic engineering.

---

## Key Terms

| Term                 | Definition |
|----------------------|------------|
| End-to-end analysis  | Examining a program’s behaviour across every layer from source to hardware |
| Working set          | The set of pages/lines actively used in a time interval |
| Bottleneck           | The resource that currently limits performance |
| Flame graph          | Visualisation of aggregated call-stack samples |

---

## Formative Exercises

### Exercise 1
A program is slow. `perf` shows that most cycles are spent in a single loop that walks a large linked list. Which layers of the hierarchy are most likely involved, and what changes might help?

**Answer**  
Memory hierarchy (poor spatial locality, many cache and TLB misses). Possible remedies: change the data structure to an array (better locality), process the list in batches, or reduce the working set.

### Exercise 2
List, in order, the major software and hardware components that participate when a user-level process calls `read` on a file that is not in the page cache.

**Answer**  
User library → `read` system call → kernel VFS → file-system driver → block layer → device driver → interrupt / DMA → page cache population → copy (or map) to user buffer → return to user space.

### Exercise 3 (deeper)
Why is it often more productive to improve locality or reduce lock contention than to buy a CPU with a higher clock frequency?

**Answer**  
Because many programs are limited by memory hierarchy behaviour or by serialisation rather than by raw instruction throughput. Raising frequency does not fix those bottlenecks and may even be prevented by power limits.

### Exercise 4 (deeper)
Describe how the concepts of temporal locality, the TLB, and demand paging work together when a process first touches a large array.

**Answer**  
The first access to each page generates a page fault (or a soft fault); the kernel allocates a frame and updates the page table. Subsequent accesses to the same page hit in the TLB. Accesses to nearby addresses also hit in the data cache because whole cache lines are fetched. Temporal locality keeps recently used pages and lines resident.

---

## Summary

- A program travels from source text through the toolchain, the loader, the CPU pipeline, the memory hierarchy and the operating system.
- Every layer examined in this course is active while the program runs.
- End-to-end reasoning — algorithm → compiler → microarchitecture → memory → OS → hardware — is the most powerful tool for understanding, optimising and troubleshooting real systems.

---

## Course Completion

You have now completed the full curriculum:

1. Foundations of Computing  
2. Digital Logic and Circuit Design  
3. Computer Organization and Processor Architecture  
4. Memory Hierarchy and Storage  
5. Low-Level Programming and Machine Code  
6. Operating Systems and Hardware Interaction  
7. Advanced Topics and System Integration  

The final assessment that follows tests the ability to integrate knowledge across all of these layers.

---

*End of Lesson 7.3*
