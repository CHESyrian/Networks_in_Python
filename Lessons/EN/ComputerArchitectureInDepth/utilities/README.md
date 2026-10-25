# Utilities

Practical reference tools and quick-lookup material that support the core lessons and deep-dives.

These files are **not** sequential lessons. Use them while studying the modules they support, or keep them open as a permanent reference.

## Contents

| Folder | Purpose | Primary modules / deep-dives |
|--------|---------|------------------------------|
| [converters/](converters/) | Number systems, IEEE 754, endianness | Module 1, Deep Dive 09 |
| [digital-logic/](digital-logic/) | Truth tables, flip-flop behaviour | Module 2, Deep Dive 01 |
| [isa-and-assembly/](isa-and-assembly/) | RISC-V cheat sheet, calling conventions | Module 5, Deep Dive 05 |
| [performance/](performance/) | AMAT, cache geometry | Module 4, Deep Dive 03 |
| [cheatsheets/](cheatsheets/) | ASCII, syscalls, privilege levels | Modules 5–6 |
| [scripts/](scripts/) | Small Python helpers | Optional practice |

## File list

```
utilities/
├── README.md
├── converters/
│   ├── number-systems.md
│   ├── ieee754.md
│   └── endianness.md
├── digital-logic/
│   ├── truth-tables.md
│   └── flip-flop-reference.md
├── isa-and-assembly/
│   ├── riscv-cheatsheet.md
│   └── calling-conventions.md
├── performance/
│   ├── amat-calculator.md
│   └── cache-geometry.md
├── cheatsheets/
│   ├── ascii.md
│   ├── linux-syscalls.md
│   └── privilege-levels.md
└── scripts/
    ├── ieee754.py
    └── amat.py
```

## How to use

1. Open the relevant utility when a lesson or exercise refers to a conversion, formula, or table.
2. Prefer working the calculation yourself first; use the utility to check.
3. Each Markdown file ends with a short **Quick practice** section (answers hidden in a collapsible block).
4. The Python scripts in `scripts/` are deliberately short and dependency-free:

```bash
python3 scripts/ieee754.py 0.1 --bits 64
python3 scripts/amat.py --l1-hit 1 --l1-miss 0.05 --l2-hit 10 --l2-miss 0.2 --mem 100
```

## Design principles

- Self-contained and scannable
- Matches the terminology used in the core lessons
- No external dependencies required for the Markdown references
- Scripts use only the Python standard library
- Optional — the course can be completed without them

---

*These materials belong to the Computer Architecture & Digital Systems curriculum.*
