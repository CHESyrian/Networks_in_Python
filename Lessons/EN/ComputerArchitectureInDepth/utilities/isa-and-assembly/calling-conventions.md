# Calling Conventions Quick Reference

**Supports:** Lesson 5.3 – C and the Machine-Level Model, Deep Dive 05

A calling convention defines how functions pass arguments, return values, and manage the stack and registers so that independently compiled modules can interoperate.

---

## 1. RISC-V (ILP32 / LP64 – simplified)

| Role                     | Registers / location              |
|--------------------------|-----------------------------------|
| Integer / pointer args   | a0–a7, then stack                 |
| Return value             | a0 (a1 if 128-bit on RV32)        |
| Return address           | ra (x1)                           |
| Stack pointer            | sp (x2), 16-byte aligned          |
| Frame pointer (optional) | s0 / fp                           |
| Callee-saved             | s0–s11, sp, ra                    |
| Caller-saved             | t0–t6, a0–a7                      |

Stack grows **downward**.

---

## 2. System V AMD64 ABI (Linux / macOS x86-64)

| Role                     | Registers / location              |
|--------------------------|-----------------------------------|
| Integer / pointer args   | rdi, rsi, rdx, rcx, r8, r9, then stack |
| Floating-point args      | xmm0–xmm7                         |
| Return value             | rax (rdx for 128-bit)             |
| Return address           | on stack                          |
| Stack pointer            | rsp, 16-byte aligned before `call`|
| Frame pointer (optional) | rbp                               |
| Callee-saved             | rbx, rbp, r12–r15                 |
| Caller-saved             | rax, rcx, rdx, rsi, rdi, r8–r11, xmm0–xmm15 |

---

## 3. Microsoft x64 ABI (Windows)

| Role                     | Registers / location              |
|--------------------------|-----------------------------------|
| Integer / pointer args   | rcx, rdx, r8, r9, then stack      |
| Floating-point args      | xmm0–xmm3                         |
| Return value             | rax                               |
| Shadow space             | 32 bytes reserved by caller       |
| Callee-saved             | rbx, rbp, rdi, rsi, r12–r15       |
| Caller-saved             | rax, rcx, rdx, r8–r11, xmm0–xmm5  |

Windows requires the caller to allocate 32 bytes of “shadow space” even when fewer than four register arguments are used.

---

## 4. ARM64 (AArch64 – AAPCS64 simplified)

| Role                     | Registers / location              |
|--------------------------|-----------------------------------|
| Integer / pointer args   | x0–x7, then stack                 |
| Floating-point args      | v0–v7                             |
| Return value             | x0 (x1 if needed)                 |
| Return address           | x30 (lr)                          |
| Stack pointer            | sp, 16-byte aligned               |
| Frame pointer (optional) | x29                               |
| Callee-saved             | x19–x29, sp                       |
| Caller-saved             | x0–x18, x30                       |

---

## 5. Common stack-frame pattern

```
higher addresses
─────────────────────────
  spilled argument n
  …
  spilled argument 8/9
─────────────────────────  ← incoming sp / previous fp
  return address
  previous frame pointer     (if used)
  saved callee-saved regs
  local variables
  outgoing argument area
─────────────────────────  ← current sp
lower addresses
```

Exact layout varies by ABI and by whether a frame pointer is maintained.

---

## 6. Practical tips for reading compiler output

1. The first few parameters almost always travel in the argument registers listed above.
2. The return address is saved by the callee only if the function itself makes further calls (non-leaf).
3. Leaf functions can be extremely compact because they need not touch the stack at all.
4. RISC-V has more integer argument registers (8) than System V AMD64 (6).

---

## 7. Quick practice

1. In the System V AMD64 ABI, which register receives the first integer argument?
2. On RISC-V, where is the return address kept?
3. Why does the Windows x64 ABI require 32 bytes of shadow space?
4. Which registers must a RISC-V callee preserve if it uses them?

<details>
<summary>Answers</summary>

1. `rdi`
2. `ra` (x1)
3. It reserves space so the callee can spill the four register arguments if needed, simplifying the ABI and varargs handling.
4. `s0`–`s11`, `sp`, and `ra` (if the function is non-leaf).

</details>
