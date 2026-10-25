# Lesson 17: Preprocessor, Build Systems, and Performance

## Learning objectives

- Use the preprocessor for include guards, feature flags, and careful macros
- Prefer functions or `static inline` over complex macros
- Write a simple Makefile with correct dependencies
- Measure before optimizing; know basic compiler optimization flags
- Complete the intermediate project design (in-memory key-value store)

## Prerequisites

Lessons 10–16.

## Preprocessor basics

Directives run before compilation:

```c
#ifdef DEBUG
#define LOG(msg) fprintf(stderr, "DEBUG: %s\n", msg)
#else
#define LOG(msg) ((void)0)
#endif
```

Macros are textual substitution — no type checking, surprising precedence, and multiple evaluation of arguments are common pitfalls.

```c
/* Dangerous */
#define SQUARE(x) x * x
/* SQUARE(1+2) → 1+2 * 1+2 → 5 */

/* Safer */
#define SQUARE(x) ((x) * (x))
```

Prefer ordinary functions or `static inline` functions when possible. Use macros for include guards, conditional compilation, and thin wrappers only.

## Makefile

```make
CC      = gcc
CFLAGS  = -std=c17 -Wall -Wextra -Wpedantic -g
LDFLAGS =

SRCS = main.c table.c
OBJS = $(SRCS:.c=.o)

app: $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

main.o: main.c table.h
table.o: table.c table.h

clean:
	rm -f app $(OBJS)

.PHONY: clean
```

Make recipes must start with a **tab**, not spaces. List header dependencies so changing a header rebuilds the right objects.

## Optimization and measurement

Release-style flags (after correctness is established):

```bash
gcc -std=c17 -Wall -Wextra -O2 -DNDEBUG source.c -o program
```

| Flag | Role |
|------|------|
| `-O0` | No optimization (default with `-g` workflows) |
| `-O2` | Good general optimization |
| `-O3` | More aggressive; measure, do not assume faster |
| `-Os` | Optimize for size |

**Measure.** Use simple timing (`clock_gettime`), or tools like `perf` on Linux. Optimize algorithms and data layout before micro-tweaking loops.

Guidelines:

1. Correctness first (tests + sanitizers)
2. Choose better algorithms / data structures
3. Improve locality (arrays over pointer-chasing when possible)
4. Profile hot spots only
5. Re-test after every change

## Intermediate final project

Build a small **in-memory key-value database** with a command-line interface.

### Requirements

- Separate modules (e.g. `table`, `io`, `main`)
- Hash table for string keys → string (or integer) values
- Dynamic strings / ownership documented
- File persistence (save / load)
- Input validation and clear error messages
- Automated tests for the table module

### Suggested commands

```text
SET key value
GET key
DEL key
SAVE path
LOAD path
QUIT
```

### Design checklist

- [ ] Headers with include guards and minimal API
- [ ] Ownership of keys and values documented
- [ ] Resize hash table under load
- [ ] All allocations checked
- [ ] Tests for put/get/del/resize
- [ ] Makefile builds and cleans cleanly
- [ ] Sanitizers clean on the test suite

## Practice

1. Add a `DEBUG` log macro controlled by a compile flag.
2. Write a Makefile for a multi-file project; add a `test` target.
3. Compare `-O0` vs `-O2` timing on a tight loop or table workload.
4. Start the key-value project: implement `put`/`get` with tests before CLI polish.

## Review questions

1. Why are function-like macros riskier than functions?
2. What must begin a Make recipe line?
3. Why measure before applying `-O3` or rewriting a loop?
4. What modules would you split the key-value project into?

## Key ideas

The preprocessor is a sharp tool — keep macros simple. Automate builds with Make. Optimize only what measurement shows matters, and never at the expense of correctness or clear ownership.
