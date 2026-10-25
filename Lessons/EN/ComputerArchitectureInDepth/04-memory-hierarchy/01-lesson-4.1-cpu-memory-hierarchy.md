# Lesson 4.1 — CPU Memory Hierarchy

**Module:** 4 – Memory Hierarchy and Storage  
**Chapter:** 14  
**Estimated Time:** 120–150 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain why a single uniform memory is insufficient for modern processors.
2. Describe the classic memory hierarchy and the characteristics of each level.
3. Define latency, bandwidth and throughput in the memory context.
4. Explain the principles of temporal and spatial locality that make hierarchies work.
5. Locate registers, L1/L2/L3 caches, main memory and secondary storage in the hierarchy.

---

## Prerequisites

- Module 3 completed (especially understanding of why a fast processor needs fast data delivery)
- Lesson 2.4 (Digital Memory Fundamentals)

---

## 1. The Memory Hierarchy Concept

A modern CPU can execute an arithmetic instruction in a fraction of a nanosecond. Main memory (DRAM) typically requires 50–100 ns or more to deliver a data item. If every instruction had to wait for DRAM, the processor would spend most of its time idle.

The solution is a **memory hierarchy**: a series of storage technologies that trade capacity for speed and cost.

![Memory hierarchy pyramid](../diagrams/12-memory-hierarchy.png)

The fundamental engineering observation is that **programs do not access memory uniformly**. They exhibit locality. By keeping the most-needed data in the fastest (and smallest) levels, the average access time can be kept close to that of the fastest level.

---

## 2. Registers, Cache, RAM and Storage

| Level            | Typical size          | Typical latency      | Technology      | Managed by      |
|------------------|-----------------------|----------------------|-----------------|-----------------|
| Registers        | 1–2 KiB total         | < 1 cycle            | Flip-flops / SRAM | Compiler / ISA |
| L1 Cache         | 32–64 KiB per core    | 1–4 cycles           | SRAM            | Hardware        |
| L2 Cache         | 256 KiB–1 MiB         | 8–15 cycles          | SRAM            | Hardware        |
| L3 Cache         | 8–64 MiB (shared)     | 20–50 cycles         | SRAM            | Hardware        |
| Main Memory      | 8–128 GiB             | 100–300 cycles       | DRAM            | Hardware + OS   |
| Secondary Storage| 256 GiB–many TB       | millions of cycles   | SSD / HDD       | OS + software   |

Each level acts as a cache for the level below it.

---

## 3. Latency, Bandwidth and Throughput

- **Latency** — the time that elapses from the moment a request is issued until the first data item arrives. Measured in time or in clock cycles.
- **Bandwidth** — the rate at which data can be transferred once a stream is established (bytes per second or bytes per cycle).
- **Throughput** — the effective amount of useful work completed per unit time; often limited by a combination of latency and bandwidth.

A memory system can have high bandwidth yet still deliver poor performance if latency is high and accesses are random. Conversely, good locality turns a high-latency memory into an effectively low-latency one.

---

## 4. Temporal and Spatial Locality

**Temporal locality**  
If a memory location is referenced, it is likely to be referenced again soon.  
(Examples: loop indices, accumulator variables, the instructions of a tight loop.)

**Spatial locality**  
If a memory location is referenced, nearby locations are likely to be referenced soon.  
(Examples: sequential instruction fetch, array traversal, sequential file reading.)

Caches exploit both forms of locality:

- Temporal locality → keep recently used blocks
- Spatial locality → fetch an entire *block* (cache line) rather than a single word

The success of the entire hierarchy rests on the empirical fact that real programs exhibit strong locality most of the time.

---

## 5. Cache Levels: L1, L2 and L3

![Cache levels](../diagrams/15-cache-levels.png)

- **L1** is split in most designs into an instruction cache (L1I) and a data cache (L1D). It is the smallest and fastest, tightly coupled to the pipeline.
- **L2** is usually unified (holds both instructions and data) and private to a core or shared by a small cluster of cores.
- **L3** (last-level cache) is typically shared among all cores on a chip and is much larger.

The exact sizes, associativities and inclusion policies vary by microarchitecture, but the hierarchical organisation is universal in high-performance processors.

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| Memory hierarchy  | Multi-level storage organisation trading speed against capacity and cost |
| Latency           | Time from request to data arrival |
| Bandwidth         | Peak data-transfer rate |
| Temporal locality | Tendency to re-reference the same location soon |
| Spatial locality  | Tendency to reference nearby locations soon |
| Cache line / block| Unit of transfer between levels of the hierarchy |

---

## Formative Exercises

### Exercise 1
Why can a programmer safely ignore the existence of caches for functional correctness, yet must understand them for performance?

**Answer**  
Caches are invisible to the ISA; they never change the observable result of a sequential program. They only change *how long* the program takes. Performance engineering therefore requires an understanding of locality and cache behaviour.

### Exercise 2
A program repeatedly reads the same 16-byte array inside a tight loop. Which form of locality is being exhibited, and which level of the hierarchy is most likely to satisfy the references after the first iteration?

**Answer**  
Temporal locality (and a little spatial locality). After the first iteration the array will reside in L1.

### Exercise 3
Give a concrete example of a program pattern that exhibits poor spatial locality.

**Answer**  
A large linked-list traversal in which successive nodes are scattered randomly through memory, or a matrix traversal that jumps by large strides.

### Exercise 4 (deeper)
Modern processors often implement an *inclusive* L3 cache (every line present in L1 or L2 is also present in L3). What is the engineering advantage of inclusion when a core must snoop or invalidate a line held by another core?

**Answer**  
The L3 (or a directory associated with it) can serve as a filter: if a line is not present in L3 it cannot be present in any private L1/L2, so many unnecessary probes of remote caches can be avoided.

### Exercise 5 (deeper)
Why is the register file not usually described as “just another cache level”?

**Answer**  
Registers are named and managed explicitly by the ISA and the compiler; they are not transparent. Caches are hardware-managed and invisible to the instruction set. The distinction is both architectural and practical.

---

## Summary

- A flat memory technology cannot simultaneously provide the capacity, speed and cost required by modern processors.
- The memory hierarchy exploits locality to give the illusion of a large, fast memory.
- Temporal and spatial locality are the empirical foundations of every caching scheme.
- Registers, L1–L3 caches, DRAM and secondary storage form a continuum of increasing capacity and latency.

---

## Next Lesson

**Lesson 4.2 — Cache Architecture**  
We examine how a cache is organised (direct-mapped, set-associative, fully associative), how hits and misses are handled, replacement policies, and write strategies.

---

*End of Lesson 4.1*
