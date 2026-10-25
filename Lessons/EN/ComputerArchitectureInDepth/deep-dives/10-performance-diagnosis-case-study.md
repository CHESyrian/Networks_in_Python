# Deep Dive — Performance Diagnosis Case Study

**Expands:** Lesson 7.1 (Performance and Parallel Computing)  
**Estimated time:** 60–75 minutes  

---

## Goal

Walk through a realistic “this code is slow” diagnosis that uses the concepts from the whole course (pipeline, caches, virtual memory, OS) and the tools (`perf`, AMAT reasoning).

---

## 1. The Symptom

A data-processing program takes 40 s on a 10 GB input.  
The developer expected ~8 s.  
`top` shows 100 % CPU, so it is not obviously I/O-bound.

---

## 2. First Measurement – Where Is Time Spent?

```bash
perf record -g ./program large_input.bin
perf report
```

The hottest frames are inside a tight loop that walks a large linked list of records:

```c
for (Node *p = head; p != NULL; p = p->next)
    sum += p->value;
```

Almost all cycles are attributed to this loop; the rest of the program is negligible.

---

## 3. Why Is a Linked-List Walk Expensive?

- Each `p->next` load is a potential **cache miss** and **TLB miss**.  
- Nodes were allocated at different times → they are scattered across many virtual pages and many cache lines.  
- Spatial locality is essentially zero; temporal locality is weak if the list is large.

Rough back-of-the-envelope AMAT:

- Assume L1 miss rate approaches 100 % for the pointer-chasing loads.  
- L2 / L3 may help a little, but DRAM latency (~100–300 cycles) still dominates.  
- Effective CPI for those loads becomes tens or hundreds instead of 1.

---

## 4. Confirming the Diagnosis

```bash
perf stat -e cache-misses,cache-references,cycles,instructions ./program \ldots
```

Observed:

- Very high cache-miss ratio  
- Low instructions-per-cycle (IPC ≪ 1)

This confirms a **memory-hierarchy** bottleneck, not an algorithmic complexity problem (the algorithm is already linear).

---

## 5. The Fix – Improve Locality

Replace the linked list with a contiguous array (or a structure-of-arrays layout):

```c
for (size_t i = 0; i < n; i++)
    sum += values[i];
```

Now consecutive iterations touch consecutive cache lines.  
Prefetchers and the cache work as intended.

After the change:

- Runtime drops from 40 s to ~7 s  
- `perf` shows far fewer cache misses and a much higher IPC  

---

## 6. Lessons That Tie the Course Together

| Layer              | What mattered |
|--------------------|---------------|
| Algorithm          | Already O(n) – not the issue |
| Data structure     | Pointer-chasing destroyed locality |
| Cache / TLB        | Miss rate dominated runtime |
| Compiler           | Could not fix the data layout for us |
| OS / virtual memory| Many pages touched → more TLB pressure |
| Measurement        | `perf` made the bottleneck visible |

The same diagnostic pattern applies to almost any performance problem: measure, localise the layer, form a hypothesis that uses the architectural model, change one thing, re-measure.

---

## Exercises

1. Why did `top` showing 100 % CPU **not** prove the program was compute-bound?  
2. What would you look for next if the array version were still slow and `perf` showed high `cycle_activity.stalls_l3_miss`?  
3. Name one situation in which a linked list is still the right data structure despite the performance cost.

**Answers**  
1. The CPU can be busy waiting for memory; it is still “busy” from the scheduler’s point of view.  
2. Main-memory bandwidth or latency; possible NUMA placement issues; consider blocking, huge pages, or a different algorithm.  
3. When the data set is tiny, or when frequent arbitrary insertions/deletions dominate and the working set stays in cache.

---

*End of Deep Dive – Performance Diagnosis Case Study*
