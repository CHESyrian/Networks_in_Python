# Advanced C Automated Practice Suite

This suite reinforces the advanced lessons with a dynamically growing integer vector. It exercises ownership, overflow-aware capacity growth, invariants, error returns, and test-driven development.

## Files

- `vector.h` — public exercise API.
- `vector_solution.c` — complete reference implementation.
- `test_vector.c` — assertion-based automated tests.
- `run_tests.sh` — strict-warning, sanitizer-enabled test runner.

## Run the reference suite

```bash
./run_tests.sh
```

## Practice workflow

1. Copy `vector_solution.c` to `vector_exercise.c`.
2. Replace one function at a time with your own implementation.
3. Change `run_tests.sh` to compile `vector_exercise.c` instead of the reference file.
4. Add tests for a capacity overflow, allocation failure strategy, and invalid arguments.
5. Run with sanitizers and inspect warnings before considering the exercise complete.

The vector owns its `int *data` allocation. `vector_free` must leave the object in a safe empty state. A successful push appends exactly one value; a failed push must not change the logical contents.
