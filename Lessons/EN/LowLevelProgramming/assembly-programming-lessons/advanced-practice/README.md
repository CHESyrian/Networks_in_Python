# Advanced Assembly Automated Practice Suite

This suite reinforces the advanced x86-64 Linux/NASM lessons with an ABI-compliant Assembly routine that counts ASCII words in a byte buffer. It exercises register contracts, bounded scanning, branches, and C interoperability.

## Files

- `word_count.asm` — complete reference implementation.
- `test_word_count.c` — C test harness with boundary and punctuation cases.
- `run_tests.sh` — NASM/GCC build-and-test runner.

## Run the suite

```bash
./run_tests.sh
```

If NASM is unavailable, the runner exits with a clear setup message rather than claiming that tests passed.

## Practice workflow

1. Copy `word_count.asm` to `word_count_exercise.asm`.
2. Reimplement `count_ascii_words` while preserving the documented ABI.
3. Change `run_tests.sh` to assemble the exercise file.
4. Add tests for embedded NUL bytes, all-ASCII punctuation, and very large buffers.
5. Use GDB to inspect `rdi`, `rsi`, `rax`, and the loop state at a breakpoint.

The function counts transitions into ASCII letters. A word is a maximal run of `A-Z` or `a-z`; digits and punctuation are separators for this exercise. It never reads beyond the supplied length.
