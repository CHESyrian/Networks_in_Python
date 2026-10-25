# Lesson 7: Pointers and Dynamic Memory

## Learning objectives

- Explain what a pointer stores (an address)
- Use `&` (address-of) and `*` (dereference) correctly
- Pass pointers so a function can modify the caller’s variables
- Allocate and free memory with `malloc` / `calloc` / `free`
- Recognize the main dynamic-memory bugs: leaks, use-after-free, double-free, overflow
- Set a pointer to `NULL` after freeing it

## Prerequisites

Lessons 1–6. Solid grasp of arrays and functions.

## What is a pointer?

A **pointer** is a variable that holds the **address** of another object.

```c
#include <stdio.h>

int main(void)
{
    int number = 42;
    int *pointer = &number;   // pointer holds the address of number

    printf("Value:           %d\n", number);
    printf("Address:         %p\n", (void *)pointer);
    printf("Through pointer: %d\n", *pointer);

    *pointer = 50;            // write through the pointer
    printf("Updated value:   %d\n", number);  // 50
    return 0;
}
```

| Expression | Meaning |
|------------|---------|
| `&number` | Address of `number` |
| `int *pointer` | `pointer` is a pointer to `int` |
| `*pointer` | The `int` living at that address |
| `NULL` | Special pointer value meaning “points nowhere” |

Never dereference an uninitialized pointer or `NULL`. That is undefined behavior.

## Why pointers exist

1. **Let a function modify the caller’s data** (pass-by-pointer)
2. **Dynamic memory** — size known only at runtime
3. **Efficient access** to large objects and arrays
4. **Data structures** — linked lists, trees, etc. (later lessons)

## Changing a caller’s variable

Because ordinary arguments are passed by value, a function receives a copy. To modify the original, pass its address:

```c
void swap(int *left, int *right)
{
    int temporary = *left;
    *left = *right;
    *right = temporary;
}

int main(void)
{
    int a = 3, b = 7;
    swap(&a, &b);
    printf("%d %d\n", a, b);  // 7 3
    return 0;
}
```

Call with `&a`, `&b`. Inside the function use `*left` and `*right`.

## Pointers and arrays

The name of an array decays to a pointer to its first element:

```c
int values[4] = {10, 20, 30, 40};
int *p = values;          // same as &values[0]
printf("%d\n", p[2]);     // 30
printf("%d\n", *(p + 2)); // also 30
```

Pointer arithmetic moves in units of the pointed-to type: `p + 1` points to the next `int`, not the next byte.

## Dynamic memory

When the size is known only at runtime, allocate from the **heap**:

```c
#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    size_t count;
    printf("How many values? ");
    if (scanf("%zu", &count) != 1 || count == 0) {
        return 1;
    }

    int *values = malloc(count * sizeof *values);
    if (values == NULL) {
        printf("Allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < count; i++) {
        values[i] = (int)i * 2;
    }

    for (size_t i = 0; i < count; i++) {
        printf("%d ", values[i]);
    }
    printf("\n");

    free(values);
    values = NULL;   // good hygiene
    return 0;
}
```

### Allocation functions

| Function | Behavior |
|----------|----------|
| `malloc(n)` | Allocates `n` bytes; contents indeterminate |
| `calloc(n, size)` | Allocates and zero-fills |
| `realloc(p, n)` | Resizes a previous allocation (advanced) |
| `free(p)` | Releases memory; `p` must have come from `malloc`/`calloc`/`realloc` |

Always check for `NULL` after allocation. Always free exactly once. After `free`, do not use the pointer again.

### Ownership rules (beginner version)

- Whoever allocates is responsible for freeing (unless ownership is explicitly transferred)
- Free every successful `malloc`/`calloc` path
- Set the pointer to `NULL` after freeing so accidental reuse is easier to catch

## The main dangers

1. **Memory leak** — allocate and never free
2. **Use-after-free** — dereference after `free`
3. **Double-free** — call `free` twice on the same pointer
4. **Buffer overflow** — write past the allocated size
5. **Dangling pointer** — pointer still holds an address that is no longer valid

Compile with sanitizers while learning:

```bash
gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined program.c -o program
```

AddressSanitizer catches many of these bugs at runtime.

## Practice

1. Write `void increment(int *value)` that adds one to the caller’s variable.
2. Dynamically allocate an array, read values into it, compute the average, then free it.
3. Write a function that returns (through a pointer parameter) the larger of two integers.
4. Allocate a string buffer large enough for a name, read the name with `fgets`, print it, and free the buffer.
5. Intentionally introduce a small leak or use-after-free, run under AddressSanitizer, and observe the report. Fix it.

## Review questions

1. What does a pointer variable store?
2. Why does `swap` need pointers instead of ordinary `int` parameters?
3. What must you do after every successful `malloc` when you no longer need the memory?
4. Name three common dynamic-memory bugs.

## Key ideas

A pointer must point to a valid object before you dereference it. Know who owns allocated memory, how long it lives, and where it is freed. Sanitizers are your friends.
