# Beginner C examples

Build any file:

```bash
gcc -std=c17 -Wall -Wextra -pedantic -g FILE.c -o FILE
```

| File | Lesson | Topic |
|------|--------|--------|
| `01_hello.c` | 1 | Hello World |
| `02_variables.c` | 2 | Types and input |
| `03_decisions.c` | 3 | if / arithmetic |
| `04_loops.c` | 4 | for / nested loops |
| `05_functions.c` | 5 | Functions |
| `06_arrays.c` | 6 | Arrays and strings |
| `07_pointers.c` | 7 | Pointers and malloc |
| `08_structs.c` | 8 | Structures |
| `09_contacts.c` | 9 | Contact book + file I/O |

```bash
for f in *.c; do gcc -std=c17 -Wall -Wextra -pedantic -g "$f" -o "${f%.c}" || exit 1; done
```
