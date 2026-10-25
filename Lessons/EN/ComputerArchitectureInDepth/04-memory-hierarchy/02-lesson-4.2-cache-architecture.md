# Lesson 4.2 — Cache Architecture

**Module:** 4 – Memory Hierarchy and Storage  
**Chapter:** 15  
**Estimated Time:** 180–210 minutes  
**Level:** Intermediate → Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain the concepts of cache line (block), tag, index and offset.
2. Compare direct-mapped, set-associative and fully-associative organisations.
3. Analyse the causes of cache misses (compulsory, capacity, conflict).
4. Describe common replacement policies (LRU, random, FIFO).
5. Contrast write-through and write-back policies, and the role of a write buffer.
6. State the basic idea of cache coherence in a multicore system.

---

## Prerequisites

- Lesson 4.1
- Comfortable with binary addressing and bit fields

---

## 1. Cache Lines and Cache Blocks

Data is transferred between memory and cache in fixed-size units called **cache lines** or **blocks** (typically 64 bytes on contemporary processors).

When a processor requests a single word, the cache fetches the entire surrounding line. This exploits spatial locality and amortises the cost of a memory access.

A cache line contains:

- The data itself
- A **tag** that identifies which memory block currently occupies the line
- Status bits (valid, dirty, coherence state, \ldots)

---

## 2. Direct-Mapped Cache

In a **direct-mapped** cache each memory block can reside in exactly one cache line. The line is chosen by a simple hash of the address, usually the middle bits (the **index**).

![Direct-mapped cache concept](../diagrams/16-direct-mapped-cache.png)

Address bits are partitioned:

```
|      Tag      |  Index  | Offset |
```

- Offset selects the byte/word inside the line
- Index selects the cache line
- Tag is compared with the stored tag to detect a hit

Advantages: simple and fast hardware.  
Disadvantage: two blocks that map to the same line will continually evict each other (**conflict misses**).

---

## 3. Set-Associative Cache

A **set-associative** cache groups several lines into a **set**. A memory block may reside in any line of its designated set.

- 2-way, 4-way, 8-way associativity are common
- Higher associativity reduces conflict misses at the cost of more comparators and a more complex replacement decision

The index field now selects the *set*; the tag comparison is performed in parallel for every way of that set.

---

## 4. Fully Associative Cache

Any memory block may reside in any cache line. There is no index field; the entire address (except the offset) is treated as a tag and compared against every line.

Fully associative caches are flexible but expensive; they are used only for small structures (TLBs, tiny victim caches, etc.).

---

## 5. Cache Hits and Cache Misses

- **Hit** — the requested data is present in the cache; the access is satisfied quickly.
- **Miss** — the data is absent; the block must be fetched from the next level.

Three classic miss categories (the “three C’s”):

| Type         | Cause                                      | Remedy ideas                     |
|--------------|--------------------------------------------|----------------------------------|
| Compulsory   | First ever reference to a block            | Prefetching                      |
| Capacity     | Working set larger than the cache          | Larger cache, better locality    |
| Conflict     | Too many blocks map to the same set/line   | Higher associativity, better hashing |

---

## 6. Cache Replacement Policies

When a new block must be brought into a set that is already full, a **victim** must be chosen.

Common policies:

- **LRU** (Least Recently Used) — good performance, moderately expensive to implement exactly for high associativity
- **Pseudo-LRU** — approximate LRU with cheaper hardware
- **Random** — simple, surprisingly effective
- **FIFO** — easy, usually inferior to LRU

---

## 7. Write-Through and Write-Back

**Write-through**  
Every store updates both the cache *and* the next level of the hierarchy. Simple, always consistent with lower levels, but generates substantial memory traffic.

**Write-back**  
A store updates only the cache line and marks it **dirty**. The line is written to the next level only when it is evicted. Reduces memory traffic; requires a dirty bit and more careful coherence management.

Most modern caches are write-back. A small **write buffer** (or store buffer) sits between the cache and the next level to absorb bursts of writes and hide latency.

---

## 8. Cache Coherence Fundamentals

In a multicore system each core has its own private caches. When two cores cache the same memory location and one of them writes, the other cores’ copies become stale.

**Cache coherence** protocols (MESI, MOESI, etc.) ensure that:

- A read always returns the most recent write
- Multiple writers are serialised

The protocols maintain a finite-state machine per cache line and exchange messages (or use a directory) to keep the states consistent. Coherence traffic and the associated latency are major performance considerations in multicore processors.

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| Cache line / block| Unit of data transfer and storage in the cache |
| Tag               | Address bits that identify which memory block occupies a line |
| Direct-mapped     | Each block maps to exactly one line |
| Set-associative   | Each block maps to a small set of lines |
| Compulsory miss   | Miss caused by the first reference to a block |
| Capacity miss     | Miss caused by the working set exceeding cache size |
| Conflict miss     | Miss caused by limited associativity |
| Write-back        | Writes update the cache; lower level is updated on eviction |
| Cache coherence   | Consistency of multiple cached copies of the same data |

---

## Formative Exercises

### Exercise 1
A direct-mapped cache has 256 lines of 64 bytes each. How many bits are needed for the index and for the offset? (Assume a 32-bit byte address.)

**Answer**  
Offset = 6 bits (2⁶ = 64). Index = 8 bits (2⁸ = 256). Tag = 32 − 8 − 6 = 18 bits.

### Exercise 2
Why does increasing associativity usually reduce the miss rate?

**Answer**  
It reduces conflict misses: more blocks that hash to the same index can coexist in the set.

### Exercise 3
A write-back cache has a dirty line that is about to be replaced. What extra memory operation must occur?

**Answer**  
The dirty line must be written back to the next level of the hierarchy before the new line can occupy the frame.

### Exercise 4 (deeper)
Explain why a write buffer can improve performance even for a write-through cache.

**Answer**  
The processor can continue as soon as the write is placed in the buffer; it does not have to wait for the write to complete at the next level. The buffer absorbs short bursts of stores.

### Exercise 5 (deeper)
In the MESI protocol a line can be in the Exclusive state. What does that state imply about other caches, and why is it useful?

**Answer**  
No other cache holds a copy of the line. The owner can write the line (transitioning to Modified) without generating a coherence transaction, reducing traffic.

---

## Summary

- Caches store blocks of data; address bits are split into tag, index and offset.
- Organisation (direct-mapped → set-associative → fully associative) trades complexity against miss rate.
- Misses are compulsory, capacity or conflict; replacement and write policies further shape performance.
- In multicore systems coherence protocols keep multiple copies consistent.

---

## Next Lesson

**Lesson 4.3 — Virtual Memory**  
We examine how the operating system and hardware cooperate to give each process the illusion of a large, private address space, and how page tables and the TLB make the translation fast.

---

*End of Lesson 4.2*
