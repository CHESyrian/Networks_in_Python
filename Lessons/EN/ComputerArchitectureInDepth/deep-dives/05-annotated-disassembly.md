# Deep Dive — Annotated Disassembly of a C Function

**Companion to Lessons 5.2 & 5.3**  
**Estimated additional time:** 90–120 minutes  

---

## Goal

Take a small C function, compile it, and read the generated x86-64 assembly line by line, connecting every instruction back to the C source and the System V AMD64 ABI.

---

## 1. The C Source

```c
long add3(long a, long b, long c) {
    long tmp = a + b;
    return tmp + c;
}
```

Compile (typical command):

```bash
gcc -O1 -S -fno-asynchronous-unwind-tables add3.c
```

(We use `-O1` so the compiler still generates readable code while removing the most obvious noise.)

---

## 2. Generated Assembly (AT&T syntax, typical)

```asm
add3:
    movq    %rdi, %rax      # 1
    addq    %rsi, %rax      # 2
    addq    %rdx, %rax      # 3
    ret                     # 4
```

---

## 3. Line-by-Line Explanation

| # | Instruction          | Meaning                                      | ABI / C connection |
|---|----------------------|----------------------------------------------|--------------------|
| 1 | `movq %rdi, %rax`    | Copy first argument into return-value register | `a` arrives in `%rdi`; we will accumulate in `%rax` |
| 2 | `addq %rsi, %rax`    | `%rax ← %rax + %rsi`                         | add `b` (second argument) |
| 3 | `addq %rdx, %rax`    | `%rax ← %rax + %rdx`                         | add `c` (third argument) |
| 4 | `ret`                | Pop return address into `%rip`               | return value is already in `%rax` |

No stack frame is needed because:

- All arguments arrived in registers.  
- No local variables required stack storage.  
- The function is a leaf (does not call other functions).  
- No callee-saved registers were used.

---

## 4. A Slightly Richer Example (with stack)

```c
long accumulate(long *arr, long n) {
    long sum = 0;
    for (long i = 0; i < n; i++)
        sum += arr[i];
    return sum;
}
```

Typical `-O1` assembly (simplified):

```asm
accumulate:
    movl    $0, %eax          # sum = 0  (eax is lower half of rax)
    testq   %rsi, %rsi        # n == 0?
    jle     .Ldone
    movq    %rdi, %rdx        # pointer
    leaq    (%rdi,%rsi,8), %rcx  # end = arr + n
.Lloop:
    addq    (%rdx), %rax      # sum += *p
    addq    $8, %rdx          # p++
    cmpq    %rcx, %rdx
    jne     .Lloop
.Ldone:
    ret
```

Observations:

- `%rdi` = `arr`, `%rsi` = `n` (ABI).  
- The loop is implemented with a pointer that advances by 8 bytes (sizeof(long)).  
- No frame pointer is used; the compiler addresses everything relative to registers.  
- The condition `i < n` has been turned into a pointer comparison against `arr+n`.

---

## 5. What to Look For When Reading Any Disassembly

1. **Prologue** – does it push `%rbp`, move `%rsp` to `%rbp`, subtract from `%rsp`?  
2. **Argument locations** – registers first, then stack.  
3. **Local variables** – negative offsets from `%rbp` or positive offsets from `%rsp`.  
4. **Calls** – `call` instruction; observe which registers are live across the call.  
5. **Epilogue** – restore callee-saved registers, leave (or move `%rbp` back), `ret`.  
6. **Optimisations** – strength reduction, induction-variable elimination, inlining, etc.

---

## Exercises

1. Why can the three-argument `add3` avoid any stack traffic?  
2. In the `accumulate` loop, why does the pointer advance by 8?  
3. If we compiled `add3` with `-O0`, what extra instructions would you expect to see?

**Answers**  
1. All data fits in the argument and return registers; the function is a leaf and uses no callee-saved registers.  
2. `sizeof(long) == 8` on LP64 platforms; pointer arithmetic scales by the pointed-to type.  
3. A full frame setup (`push %rbp; mov %rsp,%rbp`), stores of the three arguments into stack slots, loads back into registers for the arithmetic, and an epilogue that tears the frame down.

---

*End of Deep Dive – Annotated Disassembly*
