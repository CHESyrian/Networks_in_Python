# Intermediate C examples

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g FILE.c -o FILE
```

| Files | Lesson | Topic |
|-------|--------|--------|
| `10_main.c` + `10_math_utils.*` | 10 | Multi-file module |
| `12_vector.c` | 12 | Dynamic vector + ownership |
| `13_list.c` | 13 | Linked list push/pop |
| `15_hashtable.c` | 15 | Hash table (owns keys) |

Multi-file build:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g 10_main.c 10_math_utils.c -o 10_app
```
