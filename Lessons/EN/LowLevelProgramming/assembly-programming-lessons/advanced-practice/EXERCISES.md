# Advanced Assembly Exercise Catalog

Use `word_count.asm` and its C harness as the base. Preserve the documented System V AMD64 ABI contract and add a scalar C reference for every optimized routine.

| Lessons | Exercise | Minimum automated checks |
|---|---|---|
| 17–19 | ELF and ABI audit | Inspect symbols/relocations; call every public function from C; verify callee-saved registers. |
| 20 | SIMD vector addition | Compare scalar and SIMD outputs, including remainder elements and zero length. |
| 21 | Multiword arithmetic | Compare 128-bit add/subtract against a C reference across carry and borrow boundaries. |
| 22 | Bounded syscall buffer scan | Test empty, full, malformed, and page-edge buffers without over-reading. |
| 23 | Atomic counter helper | Compare concurrent totals with expected totals under repeated contention. |
| 24 | Hot-path word index | Compare Assembly tokenization and hashing with the reference for punctuation and long buffers. |

For each routine, test zero-length input, maximum supported length, misalignment where allowed, error paths, and ABI register preservation. Use GDB and `readelf`/`objdump` as part of the review, not only after a failure.
