# Lesson 16: Errors, Debugging, and Testing

## Learning objectives

- Distinguish user errors, resource failures, and programmer bugs
- Return structured status codes and use `errno` / `perror` correctly
- Apply `assert` only for internal invariants
- Use sanitizers and a debugger effectively
- Write small automated tests for pure functions and modules

## Prerequisites

Intermediate lessons through 15. Multi-file programs and ownership in place.

## Return error status

Define clear results:

```c
typedef enum {
    RESULT_OK = 0,
    RESULT_INVALID_ARGUMENT,
    RESULT_OUT_OF_MEMORY,
    RESULT_IO_ERROR,
    RESULT_NOT_FOUND
} Result;
```

Patterns:

- Return `Result` and write outputs through pointer parameters
- Or return an allocated object with documented ownership and use `NULL` for failure (less informative)

Never ignore failures from `fopen`, `malloc`, `fread`, `fwrite`, or similar.

## `errno` and `perror`

Many library and POSIX functions set `errno` on failure:

```c
FILE *file = fopen(path, "r");
if (file == NULL) {
    perror(path);   /* uses errno immediately */
    return RESULT_IO_ERROR;
}
```

Call `perror` (or `strerror`) right after the failing call; a later library call may change `errno`.

## Assertions

Use `assert` for conditions that mean **the programmer made a mistake**, not for ordinary user input:

```c
assert(buffer != NULL);
assert(index < length);
```

Invalid user input should return an error status, not abort. Compile with `-DNDEBUG` to disable asserts in release builds if desired.

## Sanitizers

During development:

```bash
gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined \
    source.c -o program
```

- **AddressSanitizer (ASan)** — buffer overflows, use-after-free, leaks (with leak detection)
- **UndefinedBehaviorSanitizer (UBSan)** — signed overflow, invalid shifts, misaligned access, etc.

Fix every report; do not ship with sanitizer findings ignored.

## Debugger essentials (GDB)

```text
break main
run
backtrace
print variable
print *pointer
next / step
continue
```

Reproduce the failure under the debugger, inspect arguments and heap structures, and confirm ownership assumptions.

## Testing

Prefer small, automated tests over manual-only checks:

```c
static int tests_failed;

#define EXPECT(cond) do { \
    if (!(cond)) { \
        fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
        tests_failed++; \
    } \
} while (0)

void test_clamp(void)
{
    EXPECT(clamp_int(50, 0, 100) == 50);
    EXPECT(clamp_int(-5, 0, 100) == 0);
    EXPECT(clamp_int(150, 0, 100) == 100);
}
```

Test:

- Normal cases
- Boundaries (empty, full, zero, max)
- Failure paths (allocation failure if you can inject it, bad input)

## Practice

1. Add a `Result` enum to an existing module and propagate errors to `main`.
2. Run a known-buggy program under ASan and fix the report.
3. Write tests for your vector or hash table (push, get, remove, resize).
4. Use GDB to step through a list `push_front` and inspect node pointers.
5. Replace a silent failure with an explicit error code and message.

## Review questions

1. When should you use `assert` vs return an error code?
2. Why call `perror` immediately after a failed `fopen`?
3. What classes of bugs do AddressSanitizer and UBSan catch?
4. Name three categories of test cases for a container API.

## Key ideas

Errors are data — return them, log them, and test them. Sanitizers and tests turn intermittent memory bugs into deterministic failures you can fix.
