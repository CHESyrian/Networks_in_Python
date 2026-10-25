# Lesson 15: Hash Tables and Data-Oriented Design

## Learning objectives

- Explain hashing, buckets, and collision handling
- Implement a separate-chaining hash table for string keys
- Document key ownership (copy vs borrow)
- Resize when the load factor grows too high
- Reason about average vs worst-case complexity

## Prerequisites

Lessons 12–14 (ownership, lists, function pointers).

## What a hash table does

A hash table maps keys to values. A **hash function** turns a key into a bucket index. A **collision strategy** handles keys that land in the same bucket.

### Separate chaining

Each bucket holds a linked list of entries:

```c
typedef struct Entry {
    char *key;
    int value;
    struct Entry *next;
} Entry;

typedef struct {
    Entry **buckets;
    size_t bucket_count;
    size_t size;
} HashTable;
```

Lookup: hash the key → select bucket → walk the chain comparing keys (e.g. `strcmp`).

## Hashing strings

A simple educational hash (djb2-style):

```c
size_t hash_text(const char *text, size_t bucket_count)
{
    size_t hash = 5381;
    for (const unsigned char *p = (const unsigned char *)text;
         *p != '\0'; p++) {
        hash = hash * 33u + *p;
    }
    return hash % bucket_count;
}
```

This is **not** cryptography. Do not use it for passwords, integrity, or security-sensitive identifiers.

## Load factor and resizing

Load factor = `size / bucket_count`. As it rises, chains lengthen and performance drops. When it crosses a threshold (commonly ~0.75), allocate a larger bucket array and **rehash** every entry into the new table.

```c
int hashtable_maybe_grow(HashTable *t)
{
    if ((double)t->size / (double)t->bucket_count < 0.75) {
        return 0; /* no need */
    }
    /* allocate new buckets, reinsert all entries, free old array */
    ...
}
```

## Ownership of keys

Decide and document one policy:

- **Table owns copies** — `put` duplicates the key; `remove`/`destroy` free it. Safest for most APIs.
- **Table borrows keys** — caller guarantees the key pointer remains valid for the entry’s lifetime. Faster, but fragile.

Mixing policies without documentation is a common source of leaks and use-after-free.

## Complexity

| Situation | Lookup / insert / delete |
|-----------|---------------------------|
| Good hash, moderate load | Average O(1) |
| Degenerate chains | O(n) |

## Data-oriented notes

- Keep hot fields together; avoid chasing many pointers in tight loops when an array of structs would do.
- Measure before micro-optimizing the hash function.
- For fixed small key sets, a sorted array + binary search can beat a hash table.

## Practice

1. Implement `put`, `get`, and `remove` for integer values keyed by strings.
2. Document whether the table owns key copies; implement that policy.
3. Add resizing; test that all entries remain reachable after growth.
4. Measure lookup time with different bucket counts and key distributions.
5. Implement `destroy` that frees every entry and the bucket array.

## Review questions

1. What is a collision, and how does separate chaining handle it?
2. Why is the educational string hash unsuitable for security use?
3. What is load factor, and why resize?
4. What must you document about key ownership?

## Key ideas

Hash tables give average O(1) access when hashing and load factor are reasonable. Ownership of keys and values must be explicit. Resize before chains become long.
