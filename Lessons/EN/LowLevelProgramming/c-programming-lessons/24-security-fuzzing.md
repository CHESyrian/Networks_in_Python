# Lesson 24: Security, Fuzzing, and Defensive C

## Learning objectives

- Treat all external input as untrusted
- Eliminate classic memory-safety flaws in parsers and protocol handlers
- Build a simple fuzz harness for a length-prefixed or text parser
- Apply compiler hardening flags and sanitizers in defensive builds
- Practice secure defaults: fail closed, bound every length, least privilege

## Prerequisites

Solid pointers/ownership, testing, and willingness to break your own code on purpose.

## Threat model (course scale)

You are not designing a high-assurance crypto module here. You **are** writing code that:

- Reads files, network bytes, or user strings
- Must not crash, corrupt memory, or execute attacker-controlled data

Most “security” failures in C systems software start as **memory safety** and **input validation** bugs.

## Defensive patterns

1. **Bounds-check every length** from the wire or file before allocating or copying.
2. Prefer bounded APIs (`snprintf`, explicit sizes); never `gets`; be careful with `strcpy`/`sprintf`.
3. Initialize memory; on parse failure, free partial state and return an error (fail closed).
4. Reject oversize inputs early (DoS via memory exhaustion).
5. Least privilege for files and sockets when the environment allows.

```c
/* Reject absurd sizes before allocating */
if (declared_len > MAX_MESSAGE) {
    return ERR_TOO_LARGE;
}
uint8_t *buf = malloc(declared_len);
if (buf == NULL) {
    return ERR_NOMEM;
}
```

## Hardening flags

```bash
gcc -std=c17 -O2 -Wall -Wextra \
    -D_FORTIFY_SOURCE=2 \
    -fstack-protector-strong \
    -fPIE -pie \
    -fno-strict-overflow \
    source.c -o tool
```

Development builds should still use **ASan/UBSan**:

```bash
gcc -std=c17 -g -O1 -fsanitize=address,undefined ...
```

## Fuzzing sketch

A fuzzer feeds mutated bytes to your entry point and watches for crashes and sanitizer failures.

```c
/* libFuzzer-style entry (conceptual) */
int LLVMFuzzerTestOneInput(const uint8_t *data, size_t size)
{
    (void)parse_message(data, size);  /* must not crash */
    return 0;
}
```

Seed with valid messages so mutations explore nearby invalid ones. Fix every crash; then add assertions for internal invariants.

## What fuzzing is not

Fuzzing does not prove correctness. It finds bugs cheaply. Combine with tests, code review, and clear contracts.

## Practice

1. Write a parser for a tiny length-prefixed message: `[u32 length][payload]`. Reject bad lengths.
2. Fuzz it (libFuzzer, AFL++, or a dumb random mutator loop + ASan).
3. Introduce a deliberate off-by-one; confirm the fuzzer or ASan catches it; fix it.
4. Add an explicit maximum payload size and tests for oversize declarations.
5. Build a release binary with hardening flags and a debug binary with sanitizers; document both in a README.

## Review questions

1. Why is “it worked on valid input” insufficient for parser safety?
2. What does `_FORTIFY_SOURCE` roughly provide?
3. Why seed a fuzzer with valid inputs?
4. Name three memory-safety bugs fuzzing often finds.

## Key ideas

Security in C starts with memory safety and untrusted input. Bound lengths, fail closed, fuzz parsers, and ship with hardening—while developing under sanitizers.
