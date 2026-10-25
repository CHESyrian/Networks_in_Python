# Lesson 21: Data Structures and Algorithm Engineering

## Learning objectives

- Choose data structures from access patterns, not only from asymptotic labels
- State and test invariants for structures you implement
- Measure constants, cache behavior, and realistic workloads
- Apply engineering discipline: correctness first, then complexity, then micro-tuning

## Prerequisites

Intermediate structures (vectors, lists, hash tables), testing, and basic performance measurement.

## Theory vs engineering

Big-O hides constant factors and the memory hierarchy. For moderate *n*:

- A contiguous array scan can beat a pointer-rich tree
- A perfect hash or sorted array can beat a general hash table
- Allocation patterns often dominate instruction choice

Always ask: **What operations are hot? What is the data size? What is the failure model?**

## Selection guide (simplified)

| Need | Candidates |
|------|------------|
| Append + index | Dynamic array |
| Frequent insert/remove at ends | Deque / ring buffer |
| FIFO with unknown size | Queue (array ring or list) |
| Key → value, average O(1) | Hash table |
| Ordered keys | Balanced tree, skip list, or sorted vector + binary search |
| Graph | Adjacency lists (vector of vectors) for sparse graphs |

## Invariants and tests

Every structure should document invariants, for example:

- Hash table: every entry is in the bucket `hash(key) % bucket_count`
- Heap: parent key ≤ children (min-heap)
- Vector: `0 ≤ length ≤ capacity`, `data == NULL` iff `capacity == 0`

Test:

- Empty and single-element cases
- Growth across capacity boundaries
- Duplicate keys / missing keys
- Random sequences of insert/delete
- Failure injection (optional): allocator returns `NULL`

## Measuring properly

1. Fix a workload that resembles production (size, key distribution, read/write mix).
2. Warm up; measure many iterations; report ranges or medians if noisy.
3. Compile with optimizations you will actually ship (`-O2`), and separately test with sanitizers.
4. Use `perf stat` or similar for counters when micro-optimizing.

```bash
perf stat -e cycles,instructions,cache-misses,branches,branch-misses ./bench
```

## Algorithm checklist

- [ ] Correct on edge cases
- [ ] Complexity stated for the operations you care about
- [ ] Memory ownership clear
- [ ] Measured on realistic data
- [ ] Simpler design preferred when performance is already “enough”

## Practice

1. Compare `qsort` on 32-bit integers vs a simple radix sort for large *n*; record times.
2. Implement a binary heap; assert heap order after every public operation in a debug build.
3. Profile a hash table under uniform keys vs a pathological set (e.g. many collisions); resize or change the hash.
4. Replace a linked-list queue with a ring buffer and measure enqueue/dequeue throughput.
5. Write a short design note: chosen structure, invariants, and rejected alternatives.

## Review questions

1. Why can an O(n) array scan beat an O(log n) tree in practice?
2. What is an invariant, and how do you use it in testing?
3. Name three workload parameters that should influence structure choice.
4. When should you stop optimizing?

## Key ideas

Pick structures for the workload, keep invariants testable, and measure on realistic data. Algorithm engineering is the loop: correct → measure → simplify or specialize → measure again.
