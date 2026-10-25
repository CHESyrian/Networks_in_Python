# Deep Dive — Speculative Execution Side Channels

**Expands:** Lesson 7.2 (Computer Architecture and Security)  
**Estimated time:** 60–75 minutes  

---

## Goal

Understand, step by step, how speculative execution can leave micro-architectural traces that an attacker measures to recover secrets, even though architectural state is correctly rolled back.

---

## 1. The Core Tension

Modern processors speculate aggressively:

- Past unresolved branches  
- Past outstanding cache misses  
- Past permission checks  

If the speculation is later found to be wrong, **architectural** state (registers, memory visible to software) is rolled back.  
**Micro-architectural** state (cache contents, branch-predictor tables, fill buffers, \ldots) is often *not* fully restored.

An attacker who can measure that micro-architectural state can learn information that speculation temporarily touched.

---

## 2. A Simplified Spectre-style Example (cache side channel)

Setup:

- Victim code contains a bounds-checked array access:
  ```c
  if (index < array_len)
      value = array[index];
      // later: use value to index another array
  ```
- Attacker controls `index` and can train the branch predictor.

Attack steps:

1. **Train** the branch predictor that the bounds check almost always succeeds.
2. **Flush** the cache lines of interest (or just wait).
3. **Invoke** the victim with an out-of-bounds `index` that points at a secret.
4. The processor **speculatively** executes the body of the `if` (because the predictor said “taken”), loads the secret into a register, and uses it to touch a second array:
   ```
   temp = probe_array[secret * 4096];
   ```
5. The bounds check eventually fails → speculative state is discarded **architecturally**.
6. The cache line corresponding to `probe_array[secret * 4096]` has nevertheless been filled.
7. Attacker **times** accesses to every entry of `probe_array`. The fast access reveals the secret.

The secret never architecturally left the victim, yet its value is visible in the cache timing.

---

## 3. Why Rollback Is Not Enough

Architectural rollback restores registers and the program counter.  
It does **not** necessarily:

- Undo cache fills  
- Undo changes to branch-predictor state  
- Drain every internal buffer that may still hold speculative data  

Those residual effects are the side channel.

---

## 4. Meltdown-class Idea (simplified)

On some older designs the permission check for a kernel address was performed late.  
Speculative execution could load a kernel secret into a register and then use it to affect the cache *before* the permission exception was raised.  
The same timing measurement recovered the secret.  
Modern CPUs and kernels (KPTI / kernel page-table isolation) close the most direct variants.

---

## 5. Mitigations (high level)

| Technique              | What it does |
|------------------------|--------------|
| Retpoline / lfence     | Restrict speculation past indirect branches or after sensitive loads |
| Site-specific fences   | Compiler or kernel inserts barriers around critical sequences |
| Page-table isolation   | Kernel addresses not mapped while user code runs |
| Microcode / hardware   | Prevent certain speculative cache fills or clear buffers on mis-speculation |
| Constant-time coding   | Secret-dependent control flow and memory indices are avoided |

Complete elimination of all side channels while preserving high performance remains an open research problem.

---

## 6. Practical Take-away for System Builders

- Speculation is essential for performance; side channels are an inherent risk of current designs.
- Security-critical code must be written with constant-time techniques and reviewed for secret-dependent accesses.
- Operating systems and hypervisors apply the hardware and software mitigations that are available; they are not optional on multi-tenant systems.

---

## Exercises

1. Why does the attacker multiply the secret by 4096 (a page size) in the probe array?  
2. If the processor fully restored the cache on every mis-speculation, would the attack still work?  
3. Name one reason constant-time cryptographic code avoids secret-dependent array indices.

**Answers**  
1. So that each possible secret value maps to a distinct cache line (or page), making the timing difference easy to observe.  
2. No – the measurable residual state would be gone.  
3. A secret-dependent index produces a secret-dependent cache footprint that an attacker can measure.

---

*End of Deep Dive – Speculative Side Channels*
