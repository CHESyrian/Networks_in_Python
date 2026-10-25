# Lesson 25: Performance, Portability, and Capstone

## Learning objectives

- Integrate correctness, testing, measurement, and documentation in one deliverable
- State portability assumptions (widths, endianness, alignment, OS APIs)
- Choose and complete a capstone that exercises advanced C skills
- Write a short design and measurement note, not only code

## Prerequisites

Lessons 18–24. You should be able to build multi-file projects with sanitizers and basic tests.

## Portability checklist

| Topic | What to document |
|-------|------------------|
| Integer widths | Fixed-width types (`stdint.h`) vs `int`/`long` |
| Endianness | Explicit byte order for on-disk/network formats |
| Alignment | Packed structs, `memcpy` for unaligned wire data |
| OS APIs | POSIX-only vs portable fallbacks |
| Compiler | C17, required warnings, sanitizer story |

Prefer `uint32_t` and friends for binary formats. Do not write `int` to disk and assume size or endianness.

## Performance process (recap)

1. Correctness and tests (including sanitizers)
2. Better algorithms and data layout
3. Reduce allocation and copying in hot paths
4. Measure (`clock_gettime`, `perf`, benchmarks)
5. Micro-optimize only what the profile names

Never claim a speedup without a before/after measurement on a fixed workload.

## Capstone options (pick one)

### A. Key-value store (completion track)

Finish the intermediate project with:

- Hash table + documented ownership
- File persistence and validation
- Tests and sanitizer-clean log
- Short README and design notes

### B. Arena-backed parser

Parse a simple binary or text format without per-node `malloc`. All nodes live in an arena; one reset frees the tree. Include invalid-input tests and optional fuzzing.

### C. Concurrent queue

Mutex-protected queue with multi-producer/multi-consumer stress tests. Must be TSan-clean. Document the locking protocol.

### D. Fuzzed protocol

Length-prefixed protocol with hardening flags, ASan/UBSan in CI-style scripts, and a fuzzer harness. Show at least one bug found and fixed by fuzzing.

## Deliverables

1. **Source** + **Makefile** (or documented build commands)
2. **Tests** and how to run them
3. **README**: build, run, ownership, portability, known limits
4. **Optional:** 1–2 pages of measurement or design discussion

## Course completion checklist

- [ ] Object model and UB awareness in day-to-day coding
- [ ] Opaque APIs or clear module boundaries
- [ ] Arena or custom allocation where it fits
- [ ] POSIX or concurrency experience exercised in code
- [ ] Defensive input handling and sanitizer/fuzzer use
- [ ] Capstone submitted with tests and documentation

## Practice

1. Write the portability section of your README before finishing features.
2. Add a benchmark target that prints a single comparable number (ops/sec or ns/op).
3. Run the full test suite under ASan and (if concurrent) TSan.
4. List three features you will **not** implement and why (scope control).

## Review questions

1. Why are fixed-width types preferred for binary formats?
2. What belongs in a capstone README beyond “how to compile”?
3. How do you know an optimization worked?
4. What is the difference between a demo and an engineered deliverable in this course?

## Key ideas

Advanced C is engineering discipline: contracts, measurement, portability notes, and defense in depth around a language that trusts you completely. The capstone proves you can combine those habits in one artifact.
