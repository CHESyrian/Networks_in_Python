# Lesson 19: Generic Libraries and Advanced Preprocessor Techniques

## Learning objectives

- Design small, reusable libraries with clear public headers and hidden internals
- Use `_Generic` (C11) for type-generic selection
- Apply X-macros carefully for parallel declarations
- Document contracts: ownership, errors, thread-safety, and ABI stability
- Prefer functions and `static inline` over complex macros

## Prerequisites

Multi-file programs, ownership, function pointers, and intermediate data structures.

## Library layout

```text
mylib/
  include/mylib.h     # public API only
  src/mylib.c         # implementation
  src/internal.h      # private shared declarations
  tests/
```

Public headers should not expose struct layouts you may want to change. Prefer **opaque pointers**:

```c
/* mylib.h */
#ifndef MYLIB_H
#define MYLIB_H

typedef struct mylib_table mylib_table;

mylib_table *mylib_table_create(void);
void         mylib_table_destroy(mylib_table *t);
int          mylib_table_put(mylib_table *t, const char *key, int value);

#endif
```

The full `struct mylib_table { ... };` lives only in the `.c` file.

## Type-generic macros with `_Generic`

```c
static inline int max_int(int a, int b) { return a > b ? a : b; }
static inline long max_long(long a, long b) { return a > b ? a : b; }
static inline double max_double(double a, double b) { return a > b ? a : b; }

#define MAX(a, b) _Generic((a), \
    int: max_int, \
    long: max_long, \
    float: max_double, \
    double: max_double, \
    default: max_double)(a, b)
```

`_Generic` selects on the type of a controlling expression. Prefer typed inline functions for the actual work so diagnostics stay clear.

## X-macros (use sparingly)

One table can generate enums, string tables, and switch cases:

```c
#define ERROR_LIST(X) \
    X(OK, "success") \
    X(NOMEM, "out of memory") \
    X(IO, "I/O error")

enum err {
#define X(name, str) ERR_##name,
    ERROR_LIST(X)
#undef X
};

static const char *err_str(enum err e)
{
    switch (e) {
#define X(name, str) case ERR_##name: return str;
        ERROR_LIST(X)
#undef X
    }
    return "unknown";
}
```

Powerful, but hard to debug. Document the table format and keep it short.

## Macro hygiene

```c
/* Bad: multiple evaluation, precedence traps */
#define SQUARE(x) x * x

/* Better */
#define SQUARE(x) ((x) * (x))

/* Best for non-trivial work: a function */
static inline int square_int(int x) { return x * x; }
```

Macros do not respect scope or types. Use them for include guards, feature tests, and thin wrappers—not for program logic.

## API design checklist

- [ ] Ownership of returned pointers documented
- [ ] Error strategy clear (codes, `NULL`, callbacks)
- [ ] `const` used on read-only parameters
- [ ] Thread-safety stated (not safe / internal lock / caller locks)
- [ ] Version macros (`MYLIB_VERSION_MAJOR`, …)
- [ ] Minimal public surface; internals hidden
- [ ] Tests that compile against the public header only

## Practice

1. Build a small opaque “integer stack” library with create/destroy/push/pop and tests.
2. Add a `_Generic` max helper for `int` and `double`.
3. Create an error enum and stringifier with an X-macro table.
4. Split a module into `api.h` (public) and `internal.h` (private); ensure tests do not include `internal.h`.
5. Deliberately put a non-`static` helper in a header and observe a multiple-definition link error; fix it.

## Review questions

1. Why hide structure layouts behind opaque pointers?
2. What problem does `_Generic` solve that macros alone handle poorly?
3. When are X-macros justified?
4. Name three items every public allocation function should document.

## Key ideas

Generics in C are manual but workable. Keep the public surface small, contracts explicit, and macros subordinate to functions. Opaque types and disciplined headers are the main tools for stable libraries.
