# Lesson 7.1 — Performance and Parallel Computing

**Module:** 7 – Advanced Topics and System Integration  
**Chapter:** 26  
**Estimated Time:** 150–180 minutes  
**Level:** Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Relate clock frequency, CPI and instruction count to overall performance.
2. State Amdahl’s Law and explain its implications for parallel speedup.
3. Describe the main sources of performance loss in multicore systems (shared caches, coherence traffic, memory bandwidth).
4. Outline basic performance-profiling techniques.
5. Discuss the interplay between performance and power/thermal constraints.

---

## Prerequisites

- Modules 3 and 4 (pipeline, caches, multicore coherence)
- Module 6 (scheduling, processes)

---

## 1. Clock Frequency and Performance

Processor performance for a given program can be expressed as:

\[
\text{Time} = \text{Instruction Count} \times \text{CPI} \times \text{Clock Cycle Time}
\]

or equivalently

\[
\text{Time} = \frac{\text{Instruction Count} \times \text{CPI}}{\text{Clock Frequency}}
\]

- **Instruction Count** depends on the algorithm, the compiler and the ISA.
- **CPI** (Cycles Per Instruction) depends on the pipeline, the memory hierarchy, branch prediction, and the mix of instruction types.
- **Clock Frequency** is limited by the critical path, power and thermal design.

Improving any one factor helps, but real gains usually require balanced attention to all three.

---

## 2. CPI and Instructions Per Cycle

Modern superscalar out-of-order processors aim for **IPC** (Instructions Per Cycle) greater than 1. Achieved IPC is limited by:

- Available instruction-level parallelism in the program
- Cache and TLB miss rates
- Branch misprediction rate
- Dependencies and resource conflicts
- Memory latency and bandwidth

A high theoretical peak IPC is useless if the memory system cannot supply data fast enough.

---

## 3. Amdahl’s Law

If a fraction \( S \) of a program is strictly sequential and the remaining \( 1-S \) can be perfectly parallelised on \( N \) processors, the maximum speedup is:

\[
\text{Speedup} \le \frac{1}{S + (1-S)/N}
\]

![Amdahl’s Law](../diagrams/25-amdahls-law.png)

Even with infinite processors the speedup cannot exceed \( 1/S \).  
Consequently, optimising the serial portion and reducing communication overheads are often more important than simply adding cores.

---

## 4. Multicore Processors

Contemporary CPUs place multiple cores on a single die (or in a single package). Each core typically has private L1 (and often L2) caches; a larger L3 is shared.

Implications:

- **Cache coherence** traffic grows with the number of cores that share data.
- **Memory bandwidth** per core decreases as more cores contend for the same DRAM channels.
- **NUMA** effects appear on multi-socket systems: local memory is faster than remote memory.
- Scheduling and data placement become first-order performance concerns.

---

## 5. Shared Memory and Cache Coherence

When several cores cache the same line, a coherence protocol (MESI, MOESI, \ldots) maintains the illusion of a single shared memory. The protocol generates invalidations or updates that travel across the on-chip interconnect.

False sharing (independent variables that happen to reside in the same cache line) can produce coherence traffic even when there is no true data sharing, destroying performance.

---

## 6. Performance Profiling

Useful techniques:

- **Statistical sampling** (`perf record` / `perf top`) — periodically records the program counter; reconstructs hot spots.
- **Hardware performance counters** — count cache misses, branch mispredictions, retired instructions, etc.
- **Tracing** — records events with precise timestamps (higher overhead).
- **Flame graphs** — visualise aggregated call stacks.

Profiling should always be performed on a realistic workload; micro-benchmarks can be misleading.

---

## 7. Power Consumption and Thermal Constraints

Dynamic power scales roughly with \( V^2 \times f \times C \).  
Raising frequency or voltage improves single-thread performance but quickly hits thermal design power (TDP) limits.

Modern processors therefore:

- Use dynamic voltage and frequency scaling (DVFS)
- Employ turbo-boost modes that temporarily raise frequency while thermal headroom exists
- Power-gate idle cores and units
- Expose power and thermal information to the OS and to applications

Energy efficiency (performance per watt) is now as important as raw performance for many markets.

---

## Key Terms

| Term            | Definition |
|-----------------|------------|
| CPI / IPC       | Cycles per instruction / Instructions per cycle |
| Amdahl’s Law    | Bound on speedup given a serial fraction |
| False sharing   | Coherence traffic caused by unrelated data in the same cache line |
| NUMA            | Non-Uniform Memory Access |
| DVFS            | Dynamic Voltage and Frequency Scaling |
| TDP             | Thermal Design Power |

---

## Formative Exercises

### Exercise 1
A program spends 90 % of its time in parallelisable code and 10 % in serial code. What is the maximum theoretical speedup on 16 cores?

**Answer**  
\[
\frac{1}{0.1 + 0.9/16} = \frac{1}{0.1 + 0.05625} \approx 6.4
\]

### Exercise 2
Why can a program with excellent algorithmic complexity still run slowly on a modern CPU?

**Answer**  
Because of poor locality (cache/TLB misses), excessive branch mispredictions, false sharing, or contention for memory bandwidth — all of which increase CPI.

### Exercise 3
What is false sharing and why is it harmful?

**Answer**  
Independent variables that reside in the same cache line cause coherence invalidations when different cores write them. The resulting traffic and cache misses can serialize execution even though there is no true data dependence.

### Exercise 4 (deeper)
A profiler shows that a loop is memory-bound. Name two concrete changes that might improve its performance.

**Answer**  
Improve locality (loop tiling, data-layout transformation), reduce the working set so it fits in cache, use software prefetching, or change the algorithm to perform more computation per memory access (arithmetic intensity).

### Exercise 5 (deeper)
Why do many contemporary systems optimise for performance-per-watt rather than absolute performance?

**Answer**  
Power delivery and cooling are limited (especially in mobile and dense server environments). Exceeding TDP forces frequency reduction or throttling; therefore the design that delivers the most useful work inside the power envelope wins.

---

## Summary

- Performance is the product of instruction count, CPI and clock frequency.
- Amdahl’s Law shows that serial sections and overheads limit parallel speedup.
- Multicore systems introduce coherence traffic, bandwidth contention and NUMA effects.
- Profiling with hardware counters and sampling is essential for finding real bottlenecks.
- Power and thermal limits are first-class constraints on modern architectures.

---

## Next Lesson

**Lesson 7.2 — Computer Architecture and Security**  
We examine how architectural features both enable and threaten security, and how modern systems mitigate classic memory-safety and side-channel attacks.

---

*End of Lesson 7.1*
