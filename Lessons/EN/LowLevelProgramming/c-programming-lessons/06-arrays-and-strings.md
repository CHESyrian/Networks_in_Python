# Lesson 6: Arrays and Strings

## Learning objectives

- Declare, initialize, and index arrays safely
- Pass arrays to functions together with their length
- Understand that a C string is a null-terminated character array
- Use the safer members of `<string.h>` (`strlen`, `strncat`, `snprintf`, …)
- Read lines with `fgets` and strip the trailing newline
- Avoid buffer overflows

## Prerequisites

Lessons 1–5. Comfortable with loops and functions.

## Arrays

An **array** holds several values of the same type in consecutive memory. Indexing starts at **0**.

```c
#include <stdio.h>

int main(void)
{
    int scores[5] = {82, 91, 76, 88, 95};

    for (int i = 0; i < 5; i++) {
        printf("scores[%d] = %d\n", i, scores[i]);
    }
    return 0;
}
```

Valid indexes for an array of length `n` are `0` … `n-1`. Reading or writing outside that range is **undefined behavior** — the program may crash, corrupt data, or appear to work until it doesn’t.

### Size and length

```c
size_t count = sizeof scores / sizeof scores[0];
```

This works only when the array is still in the same scope where it was declared (not after it has decayed to a pointer).

### Passing arrays to functions

When you pass an array to a function it **decays** to a pointer to its first element. The function no longer knows the length, so you must pass the length separately:

```c
void print_scores(const int scores[], size_t count)
{
    for (size_t i = 0; i < count; i++) {
        printf("%d ", scores[i]);
    }
    printf("\n");
}
```

Prefer `const` when the function will not modify the elements.

### Multidimensional arrays (brief)

```c
int grid[3][4] = {
    {1, 2, 3, 4},
    {5, 6, 7, 8},
    {9, 10, 11, 12}
};
```

Nested loops are the natural way to walk them.

## Strings

C has no built-in string type. A **string** is an array of `char` that ends with the null character `'\0'`.

```c
char name[] = "Ada";   // {'A', 'd', 'a', '\0'}
printf("%s\n", name);
```

The compiler adds the terminating `'\0'` for string literals. When you build a string character by character you must place the `'\0'` yourself.

### Essential `<string.h>` functions

```c
#include <stdio.h>
#include <string.h>

int main(void)
{
    char first[40] = "Ada";
    char last[] = "Lovelace";

    printf("Length: %zu\n", strlen(first));

    /* Safer concatenation: always leave room for '\0' */
    size_t remaining = sizeof first - strlen(first) - 1;
    strncat(first, " ", remaining);
    remaining = sizeof first - strlen(first) - 1;
    strncat(first, last, remaining);

    printf("Name: %s\n", first);
    return 0;
}
```

| Function | Purpose | Caution |
|----------|---------|---------|
| `strlen` | Length excluding `'\0'` | Needs a valid null-terminated string |
| `strcpy` | Copy | Can overflow — prefer `snprintf` or bounded copies |
| `strncpy` | Bounded copy | May omit `'\0'` if source is long |
| `strcat` / `strncat` | Concatenate | Destination must have enough space |
| `strcmp` | Compare | Returns <0, 0, >0 |
| `strcspn` | Span until a set of chars | Useful for stripping newlines |

Modern preference: build strings with `snprintf` when possible — it always null-terminates (if the buffer size is > 0) and reports how many characters would have been written.

```c
char buffer[32];
snprintf(buffer, sizeof buffer, "%s %d", "score", 42);
```

## Reading a line safely

`scanf("%s", …)` stops at the first whitespace and is hard to bound correctly. Prefer `fgets`:

```c
char line[100];
if (fgets(line, sizeof line, stdin) != NULL) {
    /* strip trailing newline if present */
    line[strcspn(line, "\n")] = '\0';
    printf("You typed: %s\n", line);
}
```

`fgets` reads at most `sizeof line - 1` characters and always adds a `'\0'` when it succeeds.

## Common mistakes

1. Off-by-one: looping to `<= n` instead of `< n`
2. Forgetting the null terminator when building a string manually
3. Using `strcpy` / `strcat` into a buffer that is too small
4. Passing an array to a function and forgetting to pass its length
5. Assuming `sizeof` still works after the array has decayed to a pointer

## Practice

1. Read five integers into an array; print their sum, minimum, and maximum.
2. Count how many vowels appear in a line of text (treat uppercase and lowercase).
3. Reverse a string **in place**.
4. Compare two names case-insensitively (use `tolower` from `<ctype.h>`).
5. Write a function `int average(const int values[], size_t count)` that returns the integer average (or 0 if count is 0).
6. Read a full name with `fgets` and print “Hello, &lt;name&gt;!”.

## Review questions

1. What is the valid index range for `int a[10]`?
2. Why must you pass the length of an array to a function?
3. What character marks the end of a C string?
4. Why is `fgets` safer than `scanf("%s", …)` for reading text?

## Key ideas

Array indexes start at zero. Track capacity at all times. Leave room for a string’s `'\0'`. Never write past the end of a buffer — that is one of the most common sources of serious bugs in C.
