# Lesson 11: Advanced Pointers and Qualifiers

## Learning objectives

- Use pointers-to-pointers when a function must update the caller’s pointer
- Apply `const` correctly to pointees and pointers
- Perform pointer arithmetic safely within array bounds
- Use `void *` only where type erasure is intentional
- Explain why returning the address of a local variable is undefined behavior

## Prerequisites

Lesson 7 (pointers and dynamic memory) and Lesson 10 (multi-file programs).

## Pointer levels

A pointer can point to another pointer:

```c
int value = 10;
int *pointer = &value;
int **pointer_to_pointer = &pointer;

**pointer_to_pointer = 25;   /* value is now 25 */
```

Multiple levels are justified when an API must change the caller’s pointer (e.g. allocate and hand back ownership, or reassign a list head). Prefer a clear return value when that is enough.

```c
/* Allocate an array; on success store the pointer in *out and return 0 */
int allocate_ints(int **out, size_t count)
{
    int *p = malloc(count * sizeof *p);
    if (p == NULL) {
        return -1;
    }
    *out = p;
    return 0;
}
```

## `const` and read-only interfaces

Placement of `const` matters:

```c
const int *p1;           /* cannot modify the int through p1 */
int *const p2 = &x;      /* p2 cannot point elsewhere */
const int *const p3 = &x; /* neither the pointer nor the int through it */
```

Read left-to-right with “pointer to”:

- `const int *` → pointer to const int  
- `int *const` → const pointer to int  

Functions that only read data should say so:

```c
size_t count_letters(const char *text);
int sum(const int *values, size_t count);
```

`const` documents the contract and lets the compiler catch accidental writes. It does not make the underlying object immutable if another non-const pointer exists.

## Pointer arithmetic

For an array object, `array + i` points to element `i`, and `*(array + i)` is the same as `array[i]`. Arithmetic is defined only within the same array (or one past the last element). Dereferencing the one-past-the-end pointer is invalid.

```c
int sum(const int *values, size_t count)
{
    int result = 0;
    for (size_t i = 0; i < count; i++) {
        result += values[i];
    }
    return result;
}
```

Walking with pointers is equivalent when bounds are known:

```c
const int *end = values + count;
for (const int *p = values; p < end; p++) {
    result += *p;
}
```

## `void *`

A `void *` can hold the address of any object type. Convert it back to the correct type before dereferencing:

```c
void *raw = malloc(n * sizeof(int));
int *ints = raw;
```

Use `void *` for generic containers and allocators, not to silence type errors. Mis-typed casts are a frequent source of subtle bugs.

## Lifetime rules

Never return the address of a local (automatic) variable:

```c
int *bad(void)
{
    int x = 42;
    return &x;   /* dangling pointer — undefined behavior */
}
```

The storage ends when the function returns. Return a value, or allocate on the heap and transfer ownership explicitly.

## Practice

1. Write a function that allocates an integer array and returns it through `int **` with a status code.
2. Add `const` to a set of read-only array and string functions; confirm accidental writes fail to compile.
3. Implement `const int *find_int(const int *values, size_t count, int target)` that returns a pointer to the first match or `NULL`.
4. Explain (in comments) why a pointer to a local must not be returned after the function ends.
5. Write a function that takes `const char *const *lines` and `size_t count` and prints each line.

## Review questions

1. When is a pointer-to-pointer necessary?
2. What is the difference between `const int *` and `int *const`?
3. Is `array + count` a valid pointer value? May you dereference it?
4. Why is returning `&local` undefined behavior?

## Key ideas

`const` is part of the API contract. Pointer arithmetic stays inside the array. Ownership and lifetime must be explicit whenever a pointer outlives the block that created the object.
