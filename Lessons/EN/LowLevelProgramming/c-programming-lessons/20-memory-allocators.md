# Lesson 20: Advanced Memory and Custom Allocators

## Learning objectives

- Explain when custom allocation helps and when the system heap is enough
- Implement a bump (arena) allocator that frees all blocks at once
- Handle alignment correctly in a custom allocator
- Discuss fragmentation, locality, and lifetime-based allocation strategies
- Integrate an arena into a small parse or request pipeline

## Prerequisites

Ownership (Lesson 12), data structures, and comfort with pointers and alignment.

## Why custom allocators?

`malloc` is general-purpose: arbitrary lifetimes, arbitrary sizes, thread-safe (usually). That generality costs:

- Per-allocation overhead and lock contention
- Poor locality when related objects are allocated far apart
- Complex failure paths when many small allocations can fail independently

Custom schemes shine when **lifetimes share a pattern**:

| Pattern | Strategy |
|---------|----------|
| Many objects, one free at end of request/frame | **Arena / bump allocator** |
| Fixed-size nodes (e.g. list nodes) | **Free list / pool** |
| Temporary scratch within a function | Stack buffers or a thread-local arena |

Do not invent a general `malloc` replacement for learning projects unless that *is* the project.

## Arena (bump) allocator

```c
typedef struct {
    unsigned char *base;
    size_t capacity;
    size_t offset;
} Arena;

int arena_init(Arena *a, size_t capacity)
{
    a->base = malloc(capacity);
    if (a->base == NULL) {
        return -1;
    }
    a->capacity = capacity;
    a->offset = 0;
    return 0;
}

static size_t align_up(size_t value, size_t align)
{
    return (value + align - 1) & ~(align - 1);
}

void *arena_alloc(Arena *a, size_t size, size_t align)
{
    size_t aligned = align_up(a->offset, align);
    if (size > a->capacity || aligned > a->capacity - size) {
        return NULL;
    }
    void *p = a->base + aligned;
    a->offset = aligned + size;
    return p;
}

void arena_reset(Arena *a)
{
    a->offset = 0;   /* all prior allocations become invalid */
}

void arena_destroy(Arena *a)
{
    free(a->base);
    a->base = NULL;
    a->capacity = a->offset = 0;
}
```

**Contract:** after `arena_reset` or `arena_destroy`, every pointer obtained from that arena is invalid. Document this loudly.

## Alignment

Objects must be placed at addresses multiple of their alignment. `align_up` above is the usual bitmask trick when `align` is a power of two. For over-aligned types, query `_Alignof(T)` (C11) or `alignof`.

## Pools (sketch)

A pool of fixed-size slots can push freed indices onto a free list for O(1) alloc/free of identical blocks. Useful for graph nodes or message structs. Still document ownership and do not mix pool pointers with `free`.

## Measuring

Compare:

1. Thousands of `malloc`/`free` pairs  
2. Same workload on an arena reset once  

Measure time and, if useful, cache behavior (`perf stat`). Expect arenas to win when the lifetime model fits.

## Practice

1. Implement `arena_init`, `arena_alloc`, `arena_reset`, `arena_destroy` with tests for alignment and OOM.
2. Build a tiny expression AST or JSON-like tree using only arena allocation; free everything with one `arena_reset`.
3. Add a scoped checkpoint API (`arena_mark` / `arena_release`) for nested lifetimes.
4. Benchmark arena vs `malloc` for 100k small allocations.
5. Document what happens to pointers after reset; write a test that would fail under ASan if a stale pointer were used (optional deliberate bug).

## Review questions

1. When is an arena a poor fit?
2. Why must `align` typically be a power of two for the bitmask `align_up`?
3. What is the ownership rule after `arena_reset`?
4. How does an arena improve locality compared to many independent `malloc` calls?

## Key ideas

Custom allocators trade generality for speed and control. Arenas are the most practical first step: match allocation to lifetime, align carefully, and invalidate all pointers on reset.
