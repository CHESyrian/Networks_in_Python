# Lesson 2: Variables, Types, Input, and Output

## Learning objectives

- Declare and initialize variables of common types
- Choose an appropriate type for whole numbers, decimals, and characters
- Print values with the correct `printf` format specifiers
- Read simple input with `scanf` and check its return value
- Use `const` for values that must not change
- Understand the difference between assignment (`=`) and comparison (later)

## Prerequisites

Lesson 1 completed. You can compile and run a small program with warnings enabled.

## Variables and types

A **variable** is a named storage location. Its **type** decides what kind of value it can hold and how much memory it occupies.

```c
#include <stdio.h>

int main(void)
{
    int age = 20;
    double temperature = 21.5;
    char initial = 'A';

    printf("Age: %d\n", age);
    printf("Temperature: %.1f\n", temperature);
    printf("Initial: %c\n", initial);
    return 0;
}
```

### Common beginner types

| Type | Typical use | Example | `printf` / `scanf` |
|------|-------------|---------|---------------------|
| `int` | Whole numbers | `42`, `-7` | `%d` |
| `long` | Larger whole numbers | `1000000L` | `%ld` |
| `float` | Single-precision decimal | `3.14f` | `%f` |
| `double` | Double-precision decimal (preferred) | `3.14159` | `%lf` (`scanf`), `%f` or `%lf` (`printf`) |
| `char` | One character | `'A'`, `'\n'` | `%c` |
| `size_t` | Sizes and counts (unsigned) | result of `sizeof` | `%zu` |

The exact size of `int` can vary by platform. When the size matters, use `sizeof`:

```c
printf("sizeof(int) = %zu bytes\n", sizeof(int));
```

### Initialization

Always initialize variables before reading them. An uninitialized local variable contains an indeterminate value.

```c
int score = 0;          // good
int mystery;            // dangerous until assigned
```

## Constants

Use `const` when a value must not be modified after initialization:

```c
const double TAX_RATE = 0.20;
const int MAX_ATTEMPTS = 3;
```

By convention many constants are written in uppercase with underscores. You can also use `#define` for simple constants, but `const` is typed and usually clearer in modern C.

## Formatted output with `printf`

`printf` replaces format specifiers with values:

```c
printf("Name: %s, age: %d, average: %.2f\n", "Ada", 36, 98.6);
```

Useful specifiers:

- `%d` — signed int
- `%u` — unsigned int
- `%ld` — long
- `%f` / `%.2f` — floating point (optional precision)
- `%c` — character
- `%s` — string (later lessons)
- `%p` — pointer (later)
- `%%` — literal percent sign

## Reading input with `scanf`

`scanf` needs the **address** of the variable, written with `&`:

```c
#include <stdio.h>

int main(void)
{
    int year;

    printf("What year were you born? ");
    if (scanf("%d", &year) != 1) {
        printf("Please enter a whole number.\n");
        return 1;
    }

    printf("You entered %d.\n", year);
    return 0;
}
```

`scanf` returns the number of successfully assigned items. Checking that return value is the simplest form of input validation.

Notes for beginners:

- For `char`, a leading space in the format (`" %c"`) skips leftover whitespace.
- `scanf` with `%s` is unsafe for unbounded input; we will use safer techniques later.
- For robust programs, prefer `fgets` + conversion. `scanf` is fine for early exercises.

## Assignment operators

```c
int score = 0;
score = score + 10;   // long form
score += 5;           // compound assignment
score++;              // increment by 1
score--;              // decrement by 1
```

The single equals sign `=` **assigns**. It does not compare. Comparison uses `==` (next lesson).

## Naming rules and style

- Names may contain letters, digits, and underscores; they must not start with a digit.
- C is case-sensitive: `Age` and `age` are different.
- Prefer clear names: `student_count` is better than `sc` or `x`.
- Avoid starting names with underscores in ordinary code (reserved for the implementation).

## Practice

1. Ask for a rectangle’s width and height (as `double`) and print its area with two decimal places.
2. Ask for a temperature in Celsius and convert it to Fahrenheit:  
   \( F = C \times 9/5 + 32 \)
3. Ask for a character and print it inside a sentence.
4. Read an age. If the value is negative, print an error message and exit with status 1.
5. Print the sizes (in bytes) of `char`, `int`, `long`, and `double` on your machine.

## Review questions

1. Why must you pass `&year` to `scanf` but not to `printf`?
2. What is the difference between `=` and `==`?
3. Why is initializing variables a good habit?
4. When would you choose `double` over `float`?

## Key ideas

Choose a type that matches the data, initialize before use, print with the matching format specifier, and validate input whenever the user can type something unexpected.
