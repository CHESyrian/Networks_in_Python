# Lesson 19: Advanced ABI and Unwinding

## Learning objectives

- Restate stack alignment and the System V red zone rules precisely
- Write correct leaf vs non-leaf function prologues
- Explain why unwind information matters for debuggers and runtime tools
- Preserve frame pointers when debugging requires them

## Prerequisites

ABI basics, stack frames, and GDB experience from the intermediate course.

## Stack alignment (again, precisely)

Before a `call`, `rsp` must be **16-byte aligned**. The `call` pushes an 8-byte return address, so on entry to the callee `rsp ≡ 8 (mod 16)`. A typical prologue:

```asm
push rbp          ; rsp changes by 8
mov  rbp, rsp
sub  rsp, 16      ; or enough to realign + allocate locals
```

Before calling another function, ensure alignment is correct again.

## The red zone

On System V AMD64 **user space**, 128 bytes **below** `rsp` are reserved as a **red zone** for temporary use by **leaf** functions (functions that do not call other functions and do not get interrupted in ways that clobber that region for your purposes).

```asm
; leaf sketch — no call, may use [rsp - 8] etc. carefully
leaf_add:
    mov rax, rdi
    add rax, rsi
    ret
```

Non-leaf functions must not store values in the red zone that need to survive a `call`—the callee or signal handling may overwrite them. When in doubt, allocate real stack space with `sub rsp, N`.

## Frame pointers and unwinding

A classic frame (`push rbp` / `mov rbp, rsp`) makes stack traces easy: walk saved `rbp` chain. Compilers may omit frame pointers (`-fomit-frame-pointer`) for performance, relying on **DWARF unwind tables** instead.

For hand-written Assembly you maintain:

- Correct CFA (canonical frame address) expectations if you ship unwind info, **or**
- Simple frame-pointer prologues while learning and debugging

GDB’s `bt` works best when frames are coherent. Broken `rsp`/`rbp` discipline produces missing or garbage backtraces.

## Variadic and FP ABI reminders

- FP arguments: `xmm0`–`xmm7`
- Variadic functions (e.g. `printf`): set `al` to the number of XMM registers used
- Large structs may be passed by pointer or split across registers—inspect `gcc -S` rather than guessing

## Practice

1. Write a leaf function that uses a few red-zone temporaries; verify under GDB that `rsp` does not move.
2. Convert it to a non-leaf function that calls `printf`; allocate stack properly and keep alignment.
3. Break alignment deliberately before `call printf`; observe the crash or corruption; fix it.
4. Compare `bt` in GDB with and without a frame-pointer prologue.
5. Compile a small C function with `gcc -S -O2` and with `-fno-omit-frame-pointer`; contrast prologues.

## Review questions

1. What is the alignment of `rsp` immediately after `call` pushes the return address?
2. Who may use the red zone, and with what restriction?
3. Why do debuggers care about frame pointers or unwind tables?
4. What must you set in `al` before calling `printf` with floating-point arguments?

## Key ideas

The ABI’s stack rules enable reliable call chains and tooling. Leaf functions may use the red zone; everyone else must allocate and align explicitly. Preserve frames while learning—optimize them away only when you understand the cost.
