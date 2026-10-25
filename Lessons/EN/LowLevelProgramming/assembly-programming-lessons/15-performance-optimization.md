# Lesson 15: Performance Measurement and Optimization

## Learning objectives

- Measure wall time and cycle counts at a basic level
- Avoid optimizing before correctness and measurement
- Apply high-impact improvements: better algorithms, less memory traffic, fewer branches
- Read simple `perf` or timer output

## Measure first

Correctness and tests come before speed. Then measure with `clock_gettime` or `perf stat ./program` on Linux (cycles, instructions, cache references, branch misses).

## High-impact levers

1. **Algorithm** — O(n log n) vs O(n²) dominates micro-tweaks
2. **Data layout** — contiguous arrays beat pointer chasing for scans
3. **Allocation** — avoid per-element `malloc` in tight loops
4. **Branches** — unpredictable branches hurt; sometimes branchless code helps
5. **Compiler** — for C, `-O2` is the usual baseline; for hand-written Assembly, clarity still matters

## Assembly-level notes

- Prefer register operations over memory when values are reused
- Align hot loops when measurement shows benefit
- `xor reg, reg` to zero is shorter than `mov reg, 0`
- Avoid partial-register stalls on older CPUs (prefer full 32/64-bit writes)

Do not rewrite clear code into opaque cleverness without numbers that justify it.

## Practice

1. Time a naive sum vs an unrolled sum of a large array.
2. Compare linked-list walk vs array walk for the same data volume.
3. Use `perf stat` on two versions of a hot loop and compare branch-miss rates.
4. Document one optimization you rejected because measurement showed no gain.

## Review questions

1. Why measure before optimizing?
2. What often matters more than instruction choice?
3. Name two metrics `perf stat` can show.
4. When is branchless code worth considering?

## Key ideas

Performance work starts with measurement and algorithms. Assembly-level tuning is the last step, not the first.
