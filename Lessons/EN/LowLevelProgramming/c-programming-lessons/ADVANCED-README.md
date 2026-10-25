# Advanced C Programming Course

This course assumes strong knowledge of C syntax, pointers, structures, dynamic memory, files, modular compilation, and debugging. Examples target **C17 on a POSIX-like system**.

## Learning goals

- Reason about the C object model, lifetime, aliasing, and undefined behavior.
- Design robust generic libraries with clear ownership and error contracts.
- Use advanced data structures, concurrency, atomics, and system interfaces.
- Analyze performance, portability, and security trade-offs.
- Build, test, and document production-quality C software.

## Lessons

18. [The C Object Model and Undefined Behavior](18-object-model-ub.md)
19. [Generic Libraries and Advanced Preprocessor Techniques](19-generic-libraries.md)
20. [Advanced Memory and Custom Allocators](20-memory-allocators.md)
21. [Data Structures and Algorithm Engineering](21-algorithm-engineering.md)
22. [POSIX Systems Programming](22-posix-systems.md)
23. [Threads, Atomics, and Lock-Free Concepts](23-concurrency-atomics.md)
24. [Security, Fuzzing, and Defensive C](24-security-fuzzing.md)
25. [Performance, Portability, and Capstone](25-performance-capstone.md)

## Engineering standard

Compile with strict warnings, use sanitizers and static analysis, write tests before optimizing, document ownership, and treat every external input as untrusted.
