# Lesson 1: Introduction and Your First Program

## Learning objectives

By the end of this lesson you will be able to:

- Explain what a compiled language is and how a C program reaches the CPU
- Write, compile, and run a simple C program
- Use single-line and multi-line comments
- Read common compiler errors and fix them
- Apply a strict but friendly compiler command with warnings enabled

## Prerequisites

- A terminal (Linux, macOS, or WSL on Windows)
- A C compiler: GCC or Clang

Check your compiler:

```bash
gcc --version
# or
clang --version
```

## What is C?

C is a compiled, general-purpose programming language created in the early 1970s. You write human-readable source code in a `.c` file. A **compiler** translates that source into machine code the processor can execute.

Typical pipeline:

1. You write `program.c`
2. The compiler produces an executable (or an object file)
3. The operating system loads and runs the executable

C sits close to the hardware: you control memory layout, types, and control flow with very little automatic safety net. That power is why C is used for operating systems, embedded devices, high-performance libraries, and the foundations of many other languages.

A C program starts executing in the `main` function.

## Hello, World!

Create a file named `hello.c`:

```c
#include <stdio.h>

int main(void)
{
    printf("Hello, World!\n");
    return 0;
}
```

### Understanding the program

| Piece | Meaning |
|-------|---------|
| `#include <stdio.h>` | Makes the standard input/output library available (needed for `printf`) |
| `int main(void)` | Program entry point. Returns an `int` status to the OS. `void` means no arguments |
| `{ ... }` | A block that groups statements |
| `printf(...)` | Prints text to standard output |
| `\n` | Newline character |
| `return 0;` | Tells the operating system the program finished successfully |
| `;` | Ends a statement |

Exact spelling, capitalization, and punctuation matter. `Printf` is not the same as `printf`.

## Comments

Comments are ignored by the compiler. Use them to explain *why*, not to restate the obvious.

```c
// Single-line comment — runs to the end of the line

/* Multi-line comment
   can span several lines
   and is useful for longer notes. */
```

Do not nest `/* ... */` comments. Prefer `//` for short notes in modern C.

## Compile and run

Recommended beginner command (C17 standard, useful warnings):

```bash
gcc -std=c17 -Wall -Wextra -pedantic hello.c -o hello
./hello
```

What the flags mean:

- `-std=c17` — use the C17 language standard
- `-Wall` — enable a solid set of warnings
- `-Wextra` — enable additional warnings
- `-pedantic` — warn about non-standard extensions
- `-o hello` — name the output executable `hello`

Treat warnings as feedback, not noise. A clean compile with zero warnings is a good habit from day one.

If you use Clang:

```bash
clang -std=c17 -Wall -Wextra -pedantic hello.c -o hello
```

## Reading error messages

Intentionally break the program (remove a semicolon or misspell `printf`) and recompile. Read the file name, line number, and the message. The compiler is usually pointing at the right neighborhood even when the exact character is one token earlier.

Common first mistakes:

- Missing semicolon
- Mismatched braces
- Using `'` instead of `"` for a string
- Forgetting `#include <stdio.h>`

## Practice

1. Change the message to include your name.
2. Print three separate lines using a single `printf` call (use `\n`).
3. Write a program that prints a small three-line ASCII shape, for example:

   ```
     *
    ***
   *****
   ```

4. Intentionally remove a semicolon, compile, read the error, then restore it.
5. Add a useful comment above `main` describing what the program does.

## Review questions

1. What is the difference between source code and an executable?
2. Why do we write `int main(void)` instead of just `main`?
3. What does `return 0;` communicate to the operating system?
4. Why enable `-Wall -Wextra` while learning?

## Key ideas

A C program is built from functions and statements. The compiler demands precision: spelling, punctuation, and types all matter. Start every program with a clean compile and clear intent.
