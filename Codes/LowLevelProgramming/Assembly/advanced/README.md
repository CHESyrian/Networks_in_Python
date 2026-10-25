# Advanced Assembly examples

Advanced topics (ELF, PIC `.so`, SIMD, atomics) are demonstrated step-by-step in the
English lessons. Use the intermediate C interop pattern to call any new global
Assembly function from a small C driver:

```bash
nasm -felf64 module.asm -o module.o
gcc driver.c module.o -o app
```

Shared library sketch (Lesson 18):

```bash
nasm -felf64 lib.asm -o lib.o
gcc -shared -o libdemo.so lib.o
gcc main.c -L. -ldemo -o app
LD_LIBRARY_PATH=. ./app
```
