# Lesson 7.2 — Computer Architecture and Security

**Module:** 7 – Advanced Topics and System Integration  
**Chapter:** 27  
**Estimated Time:** 150–180 minutes  
**Level:** Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain how privilege levels and memory protection form the foundation of isolation.
2. Describe classic stack-based buffer overflows at a conceptual level.
3. List the principal hardware and software mitigations (NX, ASLR, stack canaries).
4. Outline the idea of speculative-execution side channels and why they are difficult to eliminate.
5. State the role of hardware security boundaries (IOMMU, TrustZone, SGX-like enclaves, Secure Boot).
6. Appreciate why binary analysis of untrusted code must be performed in isolation.

---

## Prerequisites

- Module 3 (privilege, pipeline, speculation)
- Module 4 (virtual memory, page protection)
- Module 5 (stack frames, C memory model)
- Module 6 (kernel vs user space)

---

## 1. Memory Protection and Privilege Boundaries

The combination of:

- Privilege levels (user vs kernel)
- Per-process page tables
- Page-protection bits (read / write / execute)

prevents a process from reading or writing another process’s memory or the kernel’s memory, and from executing data as code (when the NX bit is honoured).

These mechanisms are the architectural foundation of every modern OS security model.

![Selected security mechanisms](../diagrams/27-security-layers.png)

---

## 2. Process Isolation

Each process possesses its own virtual address space. The kernel switches the page-table base register on a context switch so that one process cannot form a physical address belonging to another.

Shared memory and memory-mapped files are deliberate, controlled exceptions that the OS mediates.

---

## 3. Stack-Based Memory Errors (conceptual)

A classic vulnerability arises when a program writes past the end of a stack-allocated buffer:

- Adjacent data (saved frame pointer, return address, other locals) can be overwritten.
- If the return address is controlled by an attacker, execution can be redirected when the function returns.

The same pattern exists for heap buffers (heap overflows) and for format-string bugs. The root cause is the combination of:

- C’s lack of automatic bounds checking
- The fact that control data lives in the same address space as ordinary data

---

## 4. Buffer Overflows as a Concept

From an architectural viewpoint a buffer overflow is simply an out-of-bounds store. Its severity comes from the *interpretation* of the overwritten data as a code address or as security-critical metadata.

Understanding the layout of a stack frame (Lesson 5.3) makes the classic attack path intelligible; the same understanding is required to appreciate the mitigations.

---

## 5. ASLR, NX and Stack Canaries

Three widely deployed mitigations:

| Mitigation | What it does |
|------------|--------------|
| **NX / XD / W^X** | Marks pages either writable or executable, never both. Injected data cannot be executed directly. |
| **ASLR** | Randomises the base addresses of the stack, heap, shared libraries and (on some systems) the executable itself. An attacker cannot reliably predict target addresses. |
| **Stack canaries** | Places a secret value between local buffers and the return address; the epilogue checks that the value is intact before returning. |

None of these is perfect in isolation; they raise the cost of exploitation and are most effective when used together with compiler and OS hardening.

---

## 6. Speculative Execution and Side Channels

Modern processors execute instructions *speculatively* past branches and even past missing data. If the speculation is later shown to be incorrect, architectural state is rolled back, but micro-architectural state (cache contents, branch-predictor state, \ldots) may retain traces.

Side-channel attacks (Spectre, Meltdown and many successors) observe those traces to infer secrets that the speculative execution was never supposed to reveal.

Mitigations include:

- Microcode and hardware changes that restrict speculation
- Kernel page-table isolation
- Compiler fences and retpolines
- Operating-system and hyper-visor work-arounds

The tension between aggressive speculation (needed for performance) and non-interference (needed for security) remains an active research and engineering area.

---

## 7. Hardware Security Boundaries

Additional architectural mechanisms create stronger isolation domains:

- **IOMMU / SMMU** — limits what a DMA-capable device may touch
- **ARM TrustZone / Intel SGX / similar enclaves** — create isolated execution environments whose memory is encrypted or otherwise protected from the rest of the system
- **Secure Boot / measured boot** — ensure that only signed firmware and bootloaders run, and record measurements for remote attestation
- **TPM / hardware root of trust** — stores keys and measurements in a separate, tamper-resistant component

These features complement the classic user/kernel boundary.

---

## 8. Safe Binary Analysis in Isolated Environments

When examining untrusted binaries (malware, potentially malicious firmware, untrusted third-party code) the analysis itself can be dangerous. Best practice is:

- Perform the work inside a virtual machine or a tightly confined container
- Disable unnecessary devices and network access
- Treat the guest as disposable
- Never run the untrusted code on a machine that holds sensitive data

The architectural knowledge developed in this course makes such analysis possible; the same knowledge makes clear why isolation is required.

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| NX / W^X          | Policy that a page is never both writable and executable |
| ASLR              | Address Space Layout Randomisation |
| Stack canary      | Secret value used to detect return-address overwrites |
| Speculative execution | Execution of instructions before it is known they are needed |
| Side channel      | Observation of micro-architectural state that leaks secrets |
| IOMMU             | Hardware that translates and filters device DMA addresses |
| Secure Boot       | Firmware verifies signatures before running the next stage |

---

## Formative Exercises

### Exercise 1
Why does the NX bit stop the simplest form of stack-smashing attack that injects shellcode onto the stack?

**Answer**  
The stack pages are marked writable but not executable; the processor refuses to fetch instructions from them.

### Exercise 2
What does ASLR make more difficult for an attacker who has already achieved a buffer overflow?

**Answer**  
Predicting the absolute addresses of useful gadgets, libraries or the stack itself; the attacker must also obtain an information leak or use other techniques to defeat the randomisation.

### Exercise 3
Why are speculative-execution side channels especially hard to eliminate completely?

**Answer**  
Speculation is deeply woven into the performance design of modern cores. Removing it entirely would cause large performance losses; selective restrictions must be carefully engineered so that they close the channels without destroying the benefits of speculation.

### Exercise 4 (deeper)
A device driver bug allows a malicious peripheral to write to arbitrary physical memory. Which hardware mechanism is designed to prevent this class of attack?

**Answer**  
An IOMMU (or SMMU) that translates and permission-checks every DMA address the device generates.

### Exercise 5 (deeper)
Explain why “defence in depth” is a sound strategy for architectural security.

**Answer**  
No single mitigation is perfect. Privilege separation, page protection, NX, ASLR, canaries, IOMMUs, Secure Boot and software hardening each raise the bar; an attacker must defeat several independent layers simultaneously.

---

## Summary

- Privilege levels and page protection provide the baseline isolation model.
- Classic memory-safety errors exploit the lack of bounds checking and the mixing of data and control information.
- NX, ASLR and canaries are practical, widely deployed mitigations.
- Speculative-execution side channels illustrate the tension between performance and security.
- Additional hardware boundaries (IOMMU, enclaves, Secure Boot) further strengthen the system.
- Analysis of untrusted binaries must itself be performed inside isolated environments.

---

## Next Lesson

**Lesson 7.3 — Complete Computer System Integration**  
We bring every layer of the course together and walk through the complete life cycle of a program from source text to running process, interacting with the hardware and the operating system.

---

*End of Lesson 7.2*
