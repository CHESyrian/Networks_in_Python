# Lesson 14: Function Pointers and Generic Interfaces

## Learning objectives

- Declare, assign, and call function pointers
- Write comparison callbacks compatible with `qsort` / `bsearch`
- Pass a context pointer to callbacks to avoid globals
- Design simple generic algorithms over `void *` and element size
- Understand the lifetime constraints of callback context

## Prerequisites

Lessons 11–13.

## Declaring and calling a function pointer

A function pointer’s type includes the return type and parameter types:

```c
int (*compare)(const void *, const void *);
```

Example comparison for integers:

```c
int compare_ints(const void *left, const void *right)
{
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);   /* avoids overflow of a - b */
}
```

Use it with the standard library:

```c
qsort(values, count, sizeof values[0], compare_ints);
```

The callback must return negative, zero, or positive. Do not write `return a - b;` when overflow is possible.

## Custom callbacks with context

```c
typedef void (*VisitInt)(int value, void *context);

void visit_array(const int *values, size_t count,
                 VisitInt visit, void *context)
{
    for (size_t i = 0; i < count; i++) {
        visit(values[i], context);
    }
}

struct Counter {
    int threshold;
    size_t count;
};

static void count_above(int value, void *context)
{
    struct Counter *c = context;
    if (value > c->threshold) {
        c->count++;
    }
}
```

`void *context` lets the caller supply state without global variables. Document whether context may be `NULL` and whether the callback may modify it.

## Typedef for readability

```c
typedef int (*CompareFn)(const void *a, const void *b);
typedef void (*VisitFn)(const void *element, void *context);
```

## Generic algorithms

`qsort` and `bsearch` work on any element type by taking `void *`, element size, and a comparison function. That flexibility shifts responsibility to you: sizes, alignment, casts, and ordering must all be correct.

A minimal generic `for_each`:

```c
void for_each(void *base, size_t count, size_t width,
              VisitFn visit, void *context)
{
    unsigned char *p = base;
    for (size_t i = 0; i < count; i++) {
        visit(p + i * width, context);
    }
}
```

## Lifetime of context

A callback must not outlive the data its context points to. If context references a local buffer, the callback may only be invoked while that buffer is still in scope.

## Practice

1. Write a callback that counts values above a threshold (with context).
2. Implement a generic `for_each` for an array of fixed-size elements.
3. Sort an array of structures by two different fields using two comparison callbacks.
4. Use `bsearch` to find an element in a sorted array.
5. Explain in comments why a callback must not outlive data referenced by its context.

## Review questions

1. What does the type `int (*)(const void *, const void *)` describe?
2. Why prefer `(a > b) - (a < b)` over `a - b` for comparisons?
3. What is the purpose of the `void *context` argument?
4. Who is responsible for correctness when using `qsort` on custom types?

## Key ideas

Function pointers enable callbacks and generic algorithms. Keep signatures precise, pass state through context, and respect lifetimes of every pointer the callback touches.
