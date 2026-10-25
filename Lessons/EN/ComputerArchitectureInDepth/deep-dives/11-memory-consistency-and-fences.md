# Deep Dive — Memory Consistency & Fences

**Expands:** Lessons 4.2 (coherence) and 7.1 (multicore)  
**Estimated time:** 60–75 minutes  

---

## Goal

Understand what “shared memory” actually guarantees to a programmer, why the hardware may reorder memory operations, and when explicit fences / barriers are required.

---

## 1. Coherence vs Consistency

- **Cache coherence** – all cores eventually see the same value for a *single* location; the MESI protocol (and friends) provide it.  
- **Memory consistency model** – the rules that govern the *order* in which stores and loads to *different* locations become visible across cores.

Coherence alone does **not** give you a simple sequential order of all memory operations.

---

## 2. Why Hardware Reorders

For performance the core may:

- Execute loads as early as possible (even out of program order)  
- Buffer stores and let them drain later  
- Let the store buffer and the cache pipeline overlap work  

These optimisations are invisible on a single core, but become visible when another core is watching.

---

## 3. A Classic Surprise

```c
// Core 0                    // Core 1
x = 1;                       while (flag == 0) /* spin */;
flag = 1;                    print(x);
```

Programmer expectation: `print` always shows 1.  

On a relaxed architecture it is possible (without fences) for Core 1 to see `flag == 1` while still seeing the old value of `x`, because the two stores on Core 0 may become visible out of order.

---

## 4. Memory Models (very brief map)

| Model              | Rough guarantee |
|--------------------|-----------------|
| Sequential consistency | All cores see a single total order that respects program order |
| TSO (x86)          | Stores are ordered; loads may pass earlier stores to different locations |
| Relaxed (ARM, POWER, RISC-V) | Many reorderings allowed unless fences are used |

x86 programmers are somewhat protected by TSO; code written for ARM or POWER must be more careful.

---

## 5. Fences / Barriers

A **fence** (barrier) instruction prevents certain reorderings:

- `mfence` / `sfence` / `lfence` (x86)  
- `dmb`, `dsb`, `isb` (ARM)  
- `fence` with predecessor/successor sets (RISC-V)

Higher-level languages expose them through:

- C11 / C++11 atomic memory orders (`memory_order_acquire`, `release`, `seq_cst`, \ldots)  
- Java `volatile`  
- Explicit barrier intrinsics

---

## 6. Practical Rules of Thumb

- If only one core writes a location and many cores read it, an acquire/release pair (or a sequential-consistency atomic) is usually enough.  
- Lock implementations already contain the necessary fences; ordinary code that uses mutexes does not need extra barriers.  
- Lock-free algorithms must be written with an explicit memory model in mind and reviewed carefully.  
- “It works on my x86 laptop” is not a proof of correctness on weaker architectures.

---

## Exercises

1. What is the difference between cache coherence and memory consistency?  
2. Why can a store buffer cause the surprise in the `flag`/`x` example?  
3. Does a normal mutex (`pthread_mutex_lock`) already provide the necessary ordering?

**Answers**  
1. Coherence is about a single location; consistency is about the ordering of operations to multiple locations.  
2. The store to `x` may still be sitting in the store buffer when the store to `flag` has already become visible to the other core.  
3. Yes – a correct mutex implementation includes the required acquire/release semantics.

---

*End of Deep Dive – Memory Consistency & Fences*
