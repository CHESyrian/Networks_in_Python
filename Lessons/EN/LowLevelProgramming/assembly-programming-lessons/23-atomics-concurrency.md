# Lesson 23: Atomics, Concurrency, and Performance Counters

## Learning objectives

- Perform atomic read-modify-write operations with `lock`-prefixed instructions
- Explain cache-line contention at a high level
- Prefer higher-level C atomics or mutexes unless instruction-level control is required
- Read basic `perf` counters related to concurrency and memory

## Prerequisites

ABI, calling C from Assembly (or vice versa), and the intermediate concurrency concepts.

## Why `lock`?

On x86, a `lock` prefix makes certain read-modify-write sequences **atomic** with respect to other processors. Example: atomic 32-bit add to a shared counter:

```asm
; atomic add 1 to dword [counter]
lock inc dword [rel counter]

; or exchange-add
mov  eax, 1
lock xadd dword [rel counter], eax   ; eax gets old value
```

Without `lock` (or a higher-level equivalent), concurrent increments on a shared memory location are data races at the language level and can lose updates at the machine level.

## Contended cache lines

When many cores write the same cache line, the line “bounces” between caches—**false sharing** if unrelated data share a line, or true contention on one counter. Symptoms: high remote cache hits, poor scaling.

Mitigations: pad hot counters to cache-line boundaries, shard counters per thread and aggregate later, or reduce update frequency.

## Prefer C11 / library atomics for most code

```c
#include <stdatomic.h>
atomic_fetch_add_explicit(&counter, 1, memory_order_relaxed);
```

Hand-written `lock` sequences are appropriate when implementing runtime primitives or teaching—not as the default application style.

## Performance counters

```bash
perf stat -e cycles,instructions,cache-misses,bus-cycles ./bench
```

For concurrency experiments, compare single-thread vs multi-thread throughput and note when adding threads stops helping.

## Practice

1. Atomic increment from two threads (spawn threads in C; shared counter updated from Assembly or C); verify the total.
2. Compare locked vs unlocked increments under contention (the unlocked version is for demonstration of loss/UB—do not ship it).
3. Pad two counters so they do not share a cache line; measure contended updates.
4. Use `perf stat` on a tight atomic loop vs a local non-atomic loop.
5. Document when you would choose a mutex over a single `lock inc`.

## Review questions

1. What does the `lock` prefix guarantee for supported instructions?
2. What is false sharing?
3. Why might more threads reduce throughput on a single shared counter?
4. Why does this course still recommend C atomics for application code?

## Key ideas

Atomics provide defined concurrent updates at a measurable cost under contention. Understand `lock` and cache lines, measure scaling, and default to clear higher-level synchronization in application code.
