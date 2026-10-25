# Advanced C Exercise Catalog

Use the vector suite as the base harness, then extend it with these exercises. Each task names the behavior your automated tests should assert.

| Lessons | Exercise | Minimum automated checks |
|---|---|---|
| 18–19 | Safe serialization helper | Round-trip fixed-width integers; reject short buffers; test endianness explicitly. |
| 20 | Arena allocator | Check alignment, exhaustion, reset behavior, and overflow rejection. |
| 21 | Binary heap | Assert heap invariant after every push/pop; test empty and duplicate values. |
| 22 | `write_all` / robust file copy | Handle short writes, `EINTR`, empty files, and large input. |
| 23 | Thread-safe bounded queue | Test producer/consumer ordering, full/empty waits, and clean shutdown. |
| 24 | Fuzzable parser | Never crash or read out of bounds for arbitrary byte buffers; cap resource use. |
| 25 | Benchmark report | Compare two implementations against the same reference outputs and inputs. |

For every exercise, include invalid arguments, boundary sizes, allocation failure behavior where injectable, and cleanup checks. Run the existing test runner with warnings and sanitizers before submitting a solution.
