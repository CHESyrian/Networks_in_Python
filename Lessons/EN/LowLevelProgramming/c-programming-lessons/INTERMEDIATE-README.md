# Intermediate C Programming Course

This course assumes that you can write small C programs, use functions and arrays, work with strings, understand basic pointers, define structures, and read/write text files.

## Learning goals

By the end of this course, you should be able to:

- Organize programs into multiple source and header files.
- Use pointers to functions, `const`, and pointer-based APIs safely.
- Allocate and resize memory with clear ownership rules.
- Implement linked lists, stacks, queues, and hash tables.
- Handle errors consistently and debug undefined behavior.
- Use the preprocessor and build tools responsibly.
- Improve performance without sacrificing correctness.
- Design a larger command-line C application.

## Lessons

10. [Multi-file Programs and Headers](10-multi-file-programs.md)
11. [Advanced Pointers and Qualifiers](11-advanced-pointers.md)
12. [Dynamic Memory and Ownership](12-memory-ownership.md)
13. [Linked Lists, Stacks, and Queues](13-linear-data-structures.md)
14. [Function Pointers and Generic Interfaces](14-function-pointers.md)
15. [Hash Tables and Data-Oriented Design](15-hash-tables.md)
16. [Errors, Debugging, and Testing](16-debugging-testing.md)
17. [Preprocessor, Build Systems, and Performance](17-build-performance.md)

## Recommended compiler command

```bash
gcc -std=c17 -Wall -Wextra -Wpedantic -Wconversion -Wshadow -g source.c -o program
```

Use sanitizers during development when available:

```bash
gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined source.c -o program
```

## Final project

Build a small in-memory key-value database with a command-line interface. Use separate modules, a hash table, dynamic strings, file persistence, validation, and automated tests.
