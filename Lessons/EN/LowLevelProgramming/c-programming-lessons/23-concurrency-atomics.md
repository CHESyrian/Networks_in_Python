# Lesson 23: Threads, Atomics, and Lock-Free Concepts

## Learning objectives

- Start threads with C11 `<threads.h>` or POSIX threads
- Protect shared data with mutexes and avoid data races
- Use `_Atomic` types for simple shared counters
- Explain memory ordering at a high level and why “relaxed” is not a default choice
- Detect races with ThreadSanitizer

## Prerequisites

Pointers, ownership, and a clear mental model of undefined behavior under concurrent access.

## Data races

If two threads access the same memory location, at least one access is a write, and the accesses are not synchronized, the behavior is **undefined** in C. Mutexes, atomics, and other synchronization restore defined behavior.

```text
Thread A          Thread B
read counter      read counter
add 1             add 1
write counter     write counter
```

Without synchronization, increments can be lost—or worse, the compiler/CPU may do something you did not expect.

## Mutex pattern

```c
#include <threads.h>
#include <stdio.h>

static mtx_t lock;
static long counter;

int worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < 100000; i++) {
        mtx_lock(&lock);
        counter++;
        mtx_unlock(&lock);
    }
    return 0;
}

int main(void)
{
    thrd_t t1, t2;
    mtx_init(&lock, mtx_plain);
    thrd_create(&t1, worker, NULL);
    thrd_create(&t2, worker, NULL);
    thrd_join(t1, NULL);
    thrd_join(t2, NULL);
    mtx_destroy(&lock);
    printf("%ld\n", counter);  /* expect 200000 */
    return 0;
}
```

Hold locks for short critical sections. Avoid calling unknown code while holding a lock (deadlock and priority issues).

## Atomics (C11)

```c
#include <stdatomic.h>

static atomic_long counter = 0;

/* inside worker */
atomic_fetch_add_explicit(&counter, 1, memory_order_relaxed);
```

Atomics provide defined concurrent updates without a mutex for simple cases. **Memory order** controls visibility of surrounding operations:

| Order | Role (simplified) |
|-------|-------------------|
| `memory_order_relaxed` | Atomicity only; no ordering guarantees toward other memory |
| `memory_order_acquire` / `release` | Publish/consume patterns for hand-offs |
| `memory_order_seq_cst` | Strongest; easiest to reason about; default for many APIs |

Start with mutexes or `seq_cst`. Use relaxed only when you have measured need and a proven protocol.

## Lock-free (conceptual)

Lock-free structures use atomics and careful protocols so at least one thread makes progress. They are easy to get wrong (ABA problem, memory reclamation). Prefer locks until you have a clear scalability bottleneck and expertise—or a trusted library.

## ThreadSanitizer

```bash
gcc -std=c17 -g -fsanitize=thread -o race race.c
./race
```

Fix every TSan report. Races are not “unlikely bugs”; they are undefined behavior.

## Practice

1. Two threads increment a shared counter under a mutex; verify the total.
2. Replace the mutex with `atomic_fetch_add`; compare code and results.
3. Remove synchronization deliberately and run under TSan; observe the report; restore safety.
4. Protect a shared linked-list push with a mutex; write a stress test.
5. Read the documentation for one `memory_order` you are not using and explain when it would matter.

## Review questions

1. What is a data race in C?
2. Why can a non-atomic `counter++` fail even if the CPU has an “increment memory” instruction?
3. When would you choose a mutex over a single atomic counter?
4. What does ThreadSanitizer detect?

## Key ideas

Shared mutable state needs synchronization. Prefer simple mutexes; use atomics for narrow cases; treat lock-free design as an advanced specialty. TSan is part of the test suite for concurrent code.
