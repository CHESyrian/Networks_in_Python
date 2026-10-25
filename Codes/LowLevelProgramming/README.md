# Course example code

Runnable samples aligned with the C and x86-64 NASM lessons under `EN/` and `AR/`.

```text
Codes/
├── C/
│   ├── beginner/       Lessons 1–9
│   ├── intermediate/   Modules, vector, list, hash table
│   └── advanced/       Arena allocator, threads
└── Assembly/
    ├── beginner/       Syscalls, loops, strings
    ├── intermediate/   C interop, bit ops
    └── advanced/       Build notes for PIC/SIMD
```

## Requirements

- **C:** GCC or Clang with C17
- **Assembly:** NASM, GNU `ld` or `gcc` as linker driver, Linux x86-64

## Quick test (C)

```bash
cd C/beginner && gcc -std=c17 -Wall -Wextra -pedantic 01_hello.c -o 01_hello && ./01_hello
cd ../intermediate && gcc -std=c17 -Wall -Wextra -pedantic 12_vector.c -o 12_vector && ./12_vector
cd ../advanced && gcc -std=c17 -Wall -Wextra -pedantic 20_arena.c -o 20_arena && ./20_arena
```

## Quick test (Assembly)

```bash
cd Assembly/beginner
nasm -felf64 01_hello.asm -o 01_hello.o && ld 01_hello.o -o 01_hello && ./01_hello
```

## Sanitizers (recommended for C)

```bash
gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined file.c -o file
```
