# Lesson 20: SIMD Algorithms with SSE and AVX

## Learning objectives

- Load and store packed data with aligned and unaligned SIMD moves
- Perform packed arithmetic on floating-point (and note integer variants)
- Handle array tails that are not multiples of the vector width
- Detect CPU features before using AVX; document requirements
- Compare scalar vs SIMD throughput on a simple kernel

## Prerequisites

Scalar SSE floating-point (intermediate), ABI for XMM argument passing, and measurement habits.

## Packed vs scalar

| Scalar | Packed (example) |
|--------|------------------|
| `addsd xmm0, xmm1` — one double | `addpd xmm0, xmm1` — two doubles |
| `addss` — one float | `addps` — four floats |

AVX extends many operations to 256-bit YMM registers (`vaddps ymm0, ymm0, ymm1` — eight floats).

```asm
; sum 4 floats already in xmm0 and xmm1 into a scalar-ish reduction (sketch)
addps xmm0, xmm1
; horizontal add / extract depends on instruction level; often finish in scalar code
```

## Alignment

- `movaps` / `vmovaps` expect aligned addresses (16 or 32 bytes).
- `movups` / `vmovups` allow unaligned access (may be slower).

For portable educational code, either align your buffers (`align 16` in NASM, aligned allocators in C) or use unaligned loads.

## Tails

If `n` is not a multiple of the lane count, process `n - (n % lanes)` with SIMD and finish the remainder with scalar code. Off-by-one here is a classic overflow.

## Feature detection

AVX may be unavailable on older CPUs. Options:

1. Document “AVX required” for the binary
2. Probe CPUID (and OSXSAVE / XGETBV for state enabled by the OS) and branch to scalar code

Calling AVX instructions when the OS has not enabled AVX state can fault.

## Measurement

Compare:

- Scalar loop adding floats
- `addps` loop with correct tail

Use the same validation checksum both times. Report times and note CPU model.

## Practice

1. Sum an array of floats with scalar code; then with `addps`; match results.
2. XOR two 16-byte buffers with XMM registers; verify against a byte loop.
3. Implement a SIMD map: multiply each float by a constant; handle tails.
4. Guard an AVX path behind a feature check or compile-time flag; provide a scalar fallback.
5. Record `perf stat` instruction counts for scalar vs SIMD on a large array.

## Review questions

1. How many single-precision lanes fit in an XMM register for `addps`?
2. When must you use unaligned loads?
3. Why is a scalar tail loop necessary?
4. What can go wrong if you run AVX code on a machine where the OS disabled AVX state?

## Key ideas

SIMD amortizes instruction overhead across lanes. Correctness requires alignment policy, tail handling, and feature detection. Measure before declaring victory.
