# Lesson 17: ELF, Linkers, and Relocations

## Learning objectives

- Identify major ELF sections and symbol bindings at a practical level
- Explain what the linker resolves versus what remains relocatable until load time
- Use `readelf`, `nm`, and `objdump` to inspect objects and executables
- Diagnose undefined-reference and multiple-definition errors from a linker perspective

## Prerequisites

Multi-file Assembly, `global`/`extern`, and C interop (intermediate track).

## What ELF is

**ELF** (Executable and Linkable Format) is the standard object and executable format on Linux. Assemblers emit **relocatable objects** (`.o`). The linker combines them into an **executable** or **shared library**, applying relocations and resolving symbols.

```bash
nasm -felf64 prog.asm -o prog.o
readelf -S prog.o          # sections
nm prog.o                  # symbols
readelf -r prog.o          # relocations
objdump -d prog.o          # disassembly
```

## Sections you will see

| Section | Role |
|---------|------|
| `.text` | Machine code |
| `.data` | Initialized writable data |
| `.rodata` | Read-only data (string literals, constants) |
| `.bss` | Zero-initialized data (space reserved, not stored as zeros in the file) |
| `.symtab` / `.strtab` | Symbol and string tables (link-time) |

## Symbols

```bash
nm prog.o
```

Common letter codes:

- `T` — text (code) symbol, global
- `t` — local text symbol
- `D` / `B` — data / BSS
- `U` — undefined (must be resolved at link time)

`global` in NASM exports a symbol; `extern` imports one. Mismatched names or missing objects produce **undefined reference** errors. Defining the same global in two objects produces **multiple definition** errors.

## Relocations

A relocation record says: “at this offset in this section, patch an address once the final layout is known.” The linker (and sometimes the dynamic loader) applies them.

When you write `call printf` or `lea rsi, [rel msg]`, the object file may contain a relocation so the final address can be fixed up.

## Static linking vs dynamic linking

- **Static:** library code copied into the executable; fewer runtime dependencies
- **Dynamic:** executable records `NEEDED` libraries; symbols resolved at load time via the dynamic linker

```bash
readelf -d ./app | grep NEEDED
ldd ./app
```

## Practice

1. Assemble two `.asm` files; use `nm` to see `T` vs `U` symbols before linking.
2. Force an undefined reference; read the linker error and fix it.
3. Compare `readelf -r` on an object before linking and on the final executable.
4. Link once with `ld` and once with `gcc` as the driver; compare `ldd` output when C libraries are involved.
5. Intentionally define the same `global` symbol in two files; observe the multiple-definition error.

## Review questions

1. What does a `U` symbol in `nm` mean?
2. Why does `.bss` not occupy large space in the object file?
3. What problem do relocations solve?
4. When would you inspect `NEEDED` entries?

## Key ideas

The linker combines sections, resolves symbols, and applies relocations. ELF inspection tools turn “mysterious link errors” into readable missing or duplicate symbols.
