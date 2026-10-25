# Beginner C Programming Course

This course introduces the C programming language from the ground up. It assumes no previous programming experience.

## Learning goals

By the end of the course, you should be able to:

- Write, compile, and run small C programs.
- Use variables, constants, operators, and input/output.
- Make decisions with `if` and `switch`.
- Repeat work with loops.
- Organize code with functions.
- Work with arrays and strings.
- Understand pointers and dynamic memory at a beginner level.
- Create simple structures and read/write text files.

## Prerequisites and tools

Install a C compiler such as GCC or Clang. Check that it works:

```bash
gcc --version
```

Compile a file with warnings enabled:

```bash
gcc -std=c17 -Wall -Wextra -pedantic program.c -o program
./program
```

## Lessons

1. [Introduction and Your First Program](01-introduction.md)
2. [Variables, Types, Input, and Output](02-variables-and-io.md)
3. [Operators and Decisions](03-operators-and-decisions.md)
4. [Loops](04-loops.md)
5. [Functions](05-functions.md)
6. [Arrays and Strings](06-arrays-and-strings.md)
7. [Pointers and Dynamic Memory](07-pointers-and-memory.md)
8. [Structures and Enumerations](08-structures.md)
9. [File Handling and Final Project](09-files-and-project.md)

## How to study

Read one lesson, type every example yourself, compile with warnings, and complete the exercises before moving on. When a program behaves unexpectedly, use small `printf` statements and inspect compiler warnings rather than guessing.

## Final project

Build a command-line contact book. Store a contact's name, phone number, and email in a structure; allow the user to add, list, search, and save contacts to a text file. The final lesson gives a suggested design.
