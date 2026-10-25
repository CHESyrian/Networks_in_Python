# Lesson 4: Loops

## Learning objectives

- Choose among `while`, `do-while`, and `for` for different situations
- Write loops that are guaranteed to terminate
- Use `break` and `continue` judiciously
- Nest loops for tables and patterns
- Accumulate sums, counts, and other running totals safely

## Prerequisites

Lessons 1–3: variables, operators, decisions.

## Why loops exist

A loop repeats a block while a condition holds. Every correct loop needs:

1. **Initialization** — set starting state
2. **Condition** — decide whether to continue
3. **Update** — change state so progress toward termination is possible

A missing or wrong update is the usual cause of an infinite loop.

## `while`

Use `while` when the number of iterations is not known in advance:

```c
#include <stdio.h>

int main(void)
{
    int number;

    printf("Enter a positive number (0 to stop): ");
    if (scanf("%d", &number) != 1) {
        return 1;
    }

    while (number != 0) {
        printf("You entered %d\n", number);
        printf("Enter another number (0 to stop): ");
        if (scanf("%d", &number) != 1) {
            break;
        }
    }
    return 0;
}
```

The condition is tested *before* each iteration. If it is already false, the body never runs.

## `do-while`

A `do-while` loop runs its body **at least once**, then tests the condition:

```c
int choice;
do {
    printf("1. Play\n2. Quit\nChoose: ");
    if (scanf("%d", &choice) != 1) {
        choice = 0;  // force another iteration on bad input
    }
} while (choice != 1 && choice != 2);
```

Menus and “keep asking until valid” patterns fit `do-while` well.

## `for`

Use `for` when you have a clear counter or iterator:

```c
for (int i = 1; i <= 5; i++) {
    printf("%d\n", i);
}
```

The three clauses are:

```text
for (initialization; condition; update)
```

In modern C (C99+) you may declare the loop variable in the initialization clause. Its scope is the loop itself.

Equivalent `while` form:

```c
int i = 1;
while (i <= 5) {
    printf("%d\n", i);
    i++;
}
```

## `break` and `continue`

- `break` — exit the nearest enclosing loop immediately
- `continue` — skip the rest of the current iteration and go to the next test/update

```c
for (int n = 1; n <= 20; n++) {
    if (n % 3 == 0) {
        continue;      // skip multiples of 3
    }
    if (n > 15) {
        break;         // stop early
    }
    printf("%d ", n);
}
```

Prefer clear conditions over heavy use of `break` / `continue`. Overusing them makes control flow harder to follow.

## Nested loops

A loop inside another is natural for grids, tables, and patterns:

```c
for (int row = 1; row <= 3; row++) {
    for (int col = 1; col <= 4; col++) {
        printf("%3d", row * col);
    }
    printf("\n");
}
```

Watch the total work: nested loops multiply iterations. A 1000×1000 double loop is a million iterations.

## Accumulation pattern

```c
int sum = 0;
int count = 0;
int value;

printf("Enter numbers, -1 to finish:\n");
while (scanf("%d", &value) == 1 && value != -1) {
    sum += value;
    count++;
}

if (count > 0) {
    printf("Sum = %d, average = %.2f\n", sum, (double)sum / count);
} else {
    printf("No numbers entered.\n");
}
```

Always protect against division by zero when computing an average.

## Common mistakes

1. Forgetting to update the loop variable → infinite loop
2. Off-by-one errors (`<=` vs `<`, starting at 0 vs 1)
3. Using `=` instead of `==` in the condition
4. Modifying the loop variable in conflicting ways inside a `for` body
5. Integer overflow when summing many large values (use a wider type if needed)

## Practice

1. Print the integers from 1 to 100.
2. Print only the even numbers from 2 to 50.
3. Read integers until the user enters `-1`, then print their sum and average.
4. Print a multiplication table from 1 through 10 (nested loops).
5. Ask for a non-negative integer and compute its factorial. Reject negative input.
6. Print a right triangle of stars of height `n` (user-supplied).

## Review questions

1. When would you choose `do-while` over `while`?
2. What are the three parts of a `for` header?
3. What is an off-by-one error? Give an example.
4. Why must the loop body change something that the condition depends on?

## Key ideas

Initialize, test, update. Pick the loop form that matches the problem, keep the condition honest, and test the edges (zero iterations, one iteration, many iterations).
