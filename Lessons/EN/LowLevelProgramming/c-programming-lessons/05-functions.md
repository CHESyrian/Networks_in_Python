# Lesson 5: Functions

## Learning objectives

- Define and call functions with parameters and return values
- Write function prototypes and place definitions after `main`
- Use `void` for functions that perform an action without returning a value
- Understand local scope and why globals are usually a bad idea
- Explain pass-by-value and its consequences
- Design small functions with a single clear responsibility

## Prerequisites

Lessons 1–4. You can use variables, decisions, and loops confidently.

## Why functions matter

Functions let you:

- Name a piece of logic
- Reuse it without copying
- Test it in isolation
- Keep `main` readable

A good function does one job and does it completely.

## Defining and calling a function

```c
#include <stdio.h>

int square(int value)
{
    return value * value;
}

int main(void)
{
    printf("%d\n", square(6));   // prints 36
    printf("%d\n", square(10));  // prints 100
    return 0;
}
```

Anatomy:

- **Return type** — `int` here; the type of the value sent back with `return`
- **Name** — `square`
- **Parameter list** — `(int value)`; names are local to the function
- **Body** — statements between `{ }`
- **Call** — `square(6)` supplies the argument

If a function has nothing to return, its return type is `void` and it may omit `return` or use a bare `return;`.

## Function prototypes

The compiler must know a function’s signature before it is called. If the definition appears *after* `main`, put a **prototype** (declaration) first:

```c
#include <stdio.h>

int maximum(int first, int second);   // prototype

int main(void)
{
    printf("%d\n", maximum(8, 13));
    return 0;
}

int maximum(int first, int second)    // definition
{
    return (first > second) ? first : second;
}
```

A prototype ends with a semicolon and has no body. Parameter names in the prototype are optional but helpful for documentation:

```c
int maximum(int, int);           // legal
int maximum(int a, int b);       // clearer
```

## `void` functions

```c
#include <stdio.h>

void print_line(char symbol, int count)
{
    for (int i = 0; i < count; i++) {
        putchar(symbol);
    }
    putchar('\n');
}

int main(void)
{
    print_line('-', 40);
    print_line('*', 10);
    return 0;
}
```

Use `void` when the function’s purpose is a side effect (printing, updating a file, etc.) rather than computing a value.

## Scope and lifetime

A variable declared inside a function or block is **local**:

- It is created when the block is entered
- It is destroyed when the block is left
- Other functions cannot see it by name

```c
void demo(void)
{
    int x = 10;          // local to demo
    if (x > 0) {
        int y = 20;      // local to this block
        printf("%d\n", y);
    }
    // y is not visible here
}
```

**Global variables** (declared outside any function) are visible everywhere and live for the whole program. They make data flow harder to track and complicate testing. Prefer parameters and return values.

## Pass-by-value

C passes ordinary arguments **by value**: the function receives a *copy*.

```c
void try_to_change(int n)
{
    n = 100;   // changes only the local copy
}

int main(void)
{
    int value = 5;
    try_to_change(value);
    printf("%d\n", value);   // still 5
    return 0;
}
```

To let a function modify the caller’s variable you need **pointers** (Lesson 7). Until then, return a new value and assign it in the caller:

```c
int increment(int n)
{
    return n + 1;
}

value = increment(value);
```

## Design guidelines

1. One responsibility per function
2. Descriptive names (`calculate_average`, not `do_stuff`)
3. Keep parameter lists short; group related data later with structures
4. Validate parameters when invalid values would cause harm
5. Prefer returning a result over printing inside a pure calculation function (easier to test)

## Practice

1. Write `int minimum(int a, int b)` that returns the smaller value.
2. Write `int is_even(int n)` that returns `1` if even, `0` otherwise.
3. Write `double celsius_to_fahrenheit(double c)`.
4. Write `void print_menu(void)` and `int read_choice(int min, int max)` that keeps asking until the user enters a value in range.
5. Write `long factorial(int n)` for non-negative `n`. Return `-1` (or another sentinel) if `n < 0`.
6. Refactor an earlier program (grade calculator or average) so that the core logic lives in functions.

## Review questions

1. What is the difference between a function declaration (prototype) and a definition?
2. What does pass-by-value mean for the caller’s variables?
3. When should a function’s return type be `void`?
4. Why are global variables usually discouraged in beginner (and intermediate) code?

## Key ideas

Functions name and isolate work. Give each one a clear job, pass data in, return results out, and keep scope as local as practical. Prototypes keep the compiler honest when definitions appear later in the file.
