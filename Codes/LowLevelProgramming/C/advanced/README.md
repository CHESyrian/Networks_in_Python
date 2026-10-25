# Advanced C examples

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g 20_arena.c -o 20_arena
gcc -std=c17 -Wall -Wextra -pedantic -g 23_threads.c -o 23_threads -pthread
```

| File | Lesson | Topic |
|------|--------|--------|
| `20_arena.c` | 20 | Bump allocator + tree nodes |
| `23_threads.c` | 23 | Mutex counter (C11 threads or pthread) |

Prefer sanitizers while exploring:

```bash
gcc -std=c17 -Wall -Wextra -g -fsanitize=address,undefined 20_arena.c -o 20_arena
```
