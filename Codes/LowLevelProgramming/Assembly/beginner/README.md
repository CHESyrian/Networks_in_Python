# Beginner Assembly examples (x86-64 Linux, NASM)

```bash
nasm -felf64 FILE.asm -o FILE.o
ld FILE.o -o FILE
./FILE
```

| File | Lesson | Topic |
|------|--------|--------|
| `01_hello.asm` | 1 | sys_write hello |
| `02_exit_status.asm` | 2 | constants / exit status |
| `04_compare.asm` | 4 | cmp / conditional exit code |
| `05_sum.asm` | 5 | loop sum 1..10 |
| `06_echo.asm` | 6 | sys_read + sys_write |
| `07_strlen.asm` | 7 | string length + write |

Debug build:

```bash
nasm -felf64 -g -F dwarf FILE.asm -o FILE.o
ld FILE.o -o FILE
gdb ./FILE
```
