# Lesson 18: The C Object Model and Undefined Behavior

## Learning objectives

- Explain object lifetime, storage duration, and effective type
- Identify common sources of undefined behavior (UB) and why optimizers assume its absence
- Distinguish undefined, unspecified, and implementation-defined behavior
- Use `memcpy` for representation copying and avoid strict-aliasing traps
- Apply sanitizers and disciplined coding to keep programs in defined territory

## Prerequisites

Strong intermediate C: pointers, ownership, multi-file programs, and debugging with sanitizers.

## Objects, lifetime, and storage duration

An **object** is a region of data storage that can represent values. Every object has:

- A **size** and **alignment**
- A **lifetime** (when storage is guaranteed to exist)
- A **storage duration**: static, thread, automatic, or allocated

| Duration | Typical declaration | Lifetime |
|----------|---------------------|----------|
| Static | file-scope, or `static` local | Entire program |
| Automatic | ordinary local | Entering to leaving the block |
| Allocated | `malloc` / `calloc` / `realloc` | Until `free` (or equivalent) |

Using an object **outside its lifetime** (dangling pointer, use-after-free, returning `&local`) is undefined behavior.

## Effective type and strict aliasing

The standard restricts which types may be used to read an object’s stored value. Accessing an object through an incompatible type can violate **strict aliasing** and be UB.

- Character types (`char`, `unsigned char`, and usually `signed char`) may inspect any object’s representation.
- `memcpy` / `memmove` are the portable tools for reinterpreting raw bytes.

```c
int x = 1;
/* Typically UB under strict aliasing:
float *fp = (float *)&x;
*fp = 1.0f;
*/

float f = 1.0f;
int bits;
memcpy(&bits, &f, sizeof bits);  /* defined representation copy */
```

Compilers optimize under the assumption that you do not break these rules (e.g. reordering loads through differently typed pointers).

## Alignment

Every type has an alignment requirement. Misaligned access is undefined on some architectures and slow or trapped on others. Allocators return memory suitable for any object with fundamental alignment; over-aligned types may need `aligned_alloc` or `posix_memalign`.

## Categories of “not fully specified”

| Kind | Meaning | Example |
|------|---------|---------|
| **Undefined behavior** | No requirements; anything may happen | Signed overflow, null deref, data race |
| **Unspecified** | One of several valid behaviors; need not document which | Order of evaluation of most arguments |
| **Implementation-defined** | Behavior must be documented by the implementation | Size of `int`, right-shift of negative values |

Never rely on a particular manifestation of UB (“it worked on my machine”).

## Common undefined behavior

| Category | Examples |
|----------|----------|
| Memory | Buffer overflow, use-after-free, double-free, null dereference |
| Arithmetic | Signed integer overflow; shift amount ≥ width or negative |
| Pointers | Invalid pointer arithmetic; indirection through invalid pointer |
| Control | Falling off the end of a non-`void` function without `return` |
| Library | Wrong `printf`/`scanf` conversion; data races on non-atomic objects |
| Types | Strict-aliasing violations; modifying a `const` object |

## `restrict`

`restrict` (C99) promises that, for the duration of a pointer’s lifetime in a scope, only that pointer (or expressions derived from it) will access the object it points to. That enables vectorization and load/store optimization. Breaking a `restrict` contract is UB.

```c
void add_arrays(size_t n,
                double *restrict out,
                const double *restrict a,
                const double *restrict b);
```

## Tools

```bash
gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined -fno-omit-frame-pointer ...
clang -fsanitize=memory   # where supported; catches more uninitialized use
```

Static analyzers and `-Wall -Wextra -Wpedantic` catch many issues before runtime. UBSan catches many arithmetic and type bugs; ASan catches spatial and temporal memory errors.

## Practice

1. List five UB patterns you have seen or can construct; write a defined alternative for each.
2. Compile a signed-overflow example with and without UBSan; observe the diagnostic.
3. Write a safe type-punning helper using `memcpy` and a unit test.
4. Audit a module for pointer lifetime issues (returns of locals, use after free).
5. Experiment with `-fstrict-aliasing` vs `-fno-strict-aliasing` on a deliberate aliasing example (for learning only).

## Review questions

1. What is the difference between undefined and implementation-defined behavior?
2. Why may optimizers delete “impossible” checks that you thought protected against UB?
3. When is `memcpy` preferable to a pointer cast for reinterpreting data?
4. What does `restrict` promise to the compiler?

## Key ideas

The abstract machine and the optimizer both assume your program has no undefined behavior. Stay inside the rules: valid lifetimes, compatible types, checked bounds, and synchronized concurrent access. Sanitizers turn many silent UB bugs into loud, fixable failures.
