# Lesson 16: Concurrency, Atomics, and Final Project

## Learning objectives

- Understand data races at a conceptual level
- Use basic atomic operations or avoid shared mutable state
- Complete the intermediate final project: a word-index program with critical paths in Assembly

## Concurrency sketch

When two threads access the same memory and at least one writes, you need synchronization. Without it you have a **data race** — undefined behavior in C and unpredictable results in machine code.

Options for educational code:

- Keep threads isolated (no shared mutable data)
- Use C11 atomics or OS locks from C, call them from Assembly
- Single-threaded design for the course project unless you explicitly add threads

## Intermediate final project: word index

Build a program that:

1. Reads text (file or stdin)
2. Normalizes words (e.g. lowercase ASCII letters)
3. Maintains a hash table of word → count
4. Prints words sorted by count or alphabetically
5. Implements performance-critical routines (hash, normalize, or compare) in Assembly

### Suggested split

| Module | Language |
|--------|----------|
| I/O, sorting, main | C |
| Hash function / string normalize | Assembly |
| Hash table structure | C |

### Requirements

- System V ABI for all Assembly entry points
- Documented ownership of strings in the table
- Tests for the hash and normalize routines
- Build with a Makefile; sanitizers clean on tests

### Extensions

- Parallel file reading (advanced)
- SIMD for case conversion (advanced)
- Persistent index on disk

## Course checklist

- [ ] Follow the System V AMD64 ABI
- [ ] Link Assembly with C via GCC
- [ ] Use stack frames and PIC-friendly addressing
- [ ] Allocate and free through documented ownership
- [ ] Measure before claiming speedups
- [ ] Completed the word-index project

## Key ideas

Concurrency demands explicit sharing rules. The project integrates ABI, modules, data structures, and measurement into one coherent program.
