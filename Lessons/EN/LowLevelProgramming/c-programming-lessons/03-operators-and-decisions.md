# Lesson 3: Operators and Decisions

## Learning objectives

- Use arithmetic, comparison, and logical operators correctly
- Distinguish integer division from floating-point division
- Write `if` / `else if` / `else` chains that are easy to read
- Use `switch` for multi-way branches on constant values
- Avoid the classic `=` vs `==` mistake
- Test boundary values in conditions

## Prerequisites

Lesson 2: variables, basic `printf` / `scanf`.

## Arithmetic operators

C provides `+`, `-`, `*`, `/`, and `%` (remainder / modulo).

```c
int total = 17;
int groups = 5;
printf("Whole groups: %d\n", total / groups);  // 3
printf("Remainder: %d\n", total % groups);     // 2
```

**Integer division truncates toward zero.** Both operands are integers, so `17 / 5` is `3`, not `3.4`.

For a decimal result, make at least one operand floating-point:

```c
double average = 17.0 / 5;   // 3.4
double also = (double)17 / 5;
```

Operator precedence (high to low, simplified):

1. `()`  
2. unary `+` `-` `!`  
3. `*` `/` `%`  
4. `+` `-`  
5. comparisons  
6. `&&`  
7. `||`  
8. assignment  

When in doubt, use parentheses. Clarity beats cleverness.

## Comparison and logical operators

Comparisons produce `1` (true) or `0` (false) in C:

| Operator | Meaning |
|----------|---------|
| `==` | equal to |
| `!=` | not equal to |
| `<` `>` `<=` `>=` | ordering |
| `&&` | logical AND (short-circuit) |
| `\|\|` | logical OR (short-circuit) |
| `!` | logical NOT |

**Never confuse `=` with `==`.**  
`if (score = 100)` assigns 100 to `score` and is always true.  
`if (score == 100)` compares.

Short-circuit evaluation: in `a && b`, if `a` is false, `b` is not evaluated. In `a || b`, if `a` is true, `b` is not evaluated. This is useful and sometimes necessary for safety.

## `if`, `else if`, and `else`

```c
#include <stdio.h>

int main(void)
{
    int score;
    printf("Score: ");
    if (scanf("%d", &score) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    if (score >= 90) {
        printf("Grade A\n");
    } else if (score >= 80) {
        printf("Grade B\n");
    } else if (score >= 70) {
        printf("Grade C\n");
    } else {
        printf("Keep practicing\n");
    }
    return 0;
}
```

Always use braces, even for a single statement. They prevent bugs when you later add another line.

Order conditions from most specific to most general when ranges overlap. Test the boundaries: 89, 90, 100, negative values.

## Conditional (ternary) operator

For simple choices:

```c
int max = (a > b) ? a : b;
```

Prefer a plain `if` when the logic is non-trivial.

## `switch`

Use `switch` when one expression is compared against several constant integer (or character) values:

```c
char command;
printf("Command (a/q): ");
scanf(" %c", &command);  // leading space skips whitespace

switch (command) {
    case 'a':
        printf("Add\n");
        break;
    case 'q':
        printf("Quit\n");
        break;
    default:
        printf("Unknown command\n");
        break;
}
```

Rules:

- Each `case` label must be a constant expression.
- `break` stops execution from falling through to the next case. Omitting `break` is occasionally intentional; document it.
- `default` handles any unmatched value.

## Common mistakes

1. Using `=` inside a condition instead of `==`
2. Integer division when a fractional result was expected
3. Missing braces leading to a dangling `else`
4. Forgetting `break` in `switch`
5. Comparing floating-point values with `==` (prefer a small epsilon later)

## Practice

1. Determine whether an integer is even or odd (`% 2`).
2. Print the largest of three integers entered by the user.
3. Build a simple calculator: read two numbers and an operator character (`+ - * /`), then use `switch` to compute the result. Guard against division by zero.
4. Decide whether a year is a leap year: divisible by 4, but not by 100 unless also by 400.
5. Read a character grade (`A`–`F`) and print a short message with `switch`.

## Review questions

1. What does `17 / 5` evaluate to? What about `17.0 / 5`?
2. Why does `if (x = 1)` compile but behave unexpectedly?
3. When is `switch` clearer than a chain of `if` / `else if`?
4. What does short-circuit evaluation mean for `&&` and `||`?

## Key ideas

Conditions decide which statements run. Write them clearly, brace every branch, test boundaries, and keep integer vs floating-point arithmetic intentional.
