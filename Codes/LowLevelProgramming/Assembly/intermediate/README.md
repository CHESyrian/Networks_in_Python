# Intermediate Assembly examples

## Call Assembly from C (`add_numbers`)

```bash
nasm -felf64 10_add.asm -o 10_add.o
gcc 10_main.c 10_add.o -o 10_add_app
./10_add_app
```

## Bit manipulation (`popcount64`)

```bash
nasm -felf64 12_popcount.asm -o 12_popcount.o
gcc 12_popcount_main.c 12_popcount.o -o 12_popcount_app
./12_popcount_app
```

| Files | Topic |
|-------|--------|
| `10_add.asm` + `10_main.c` | System V ABI / C interop |
| `12_popcount.asm` + `12_popcount_main.c` | Bit loop + C driver |
