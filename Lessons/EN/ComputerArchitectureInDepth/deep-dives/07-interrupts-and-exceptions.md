# Deep Dive — Interrupts & Exception Handling

**Expands:** Lesson 6.1 (Operating System Architecture)  
**Estimated time:** 75–90 minutes  

---

## Goal

Understand the precise sequence that occurs when the CPU transfers control from user mode to the kernel because of an interrupt or an exception, and how control later returns.

---

## 1. Interrupts vs Exceptions (reminder)

| Kind        | Cause                              | Synchronous with instruction? |
|-------------|------------------------------------|-------------------------------|
| Interrupt   | External device (timer, disk, NIC) | No (asynchronous)             |
| Exception   | Instruction itself (page fault, syscall, divide-by-zero, illegal opcode) | Yes |

Both use the same broad hardware mechanism: the processor saves a minimal amount of state and vectors to a handler.

---

## 2. The Vector / Descriptor Table

On x86-64 the **Interrupt Descriptor Table (IDT)** is an array of 256 entries.  
Each entry describes:

- The address of the handler (or a task gate in older modes)
- The code-segment selector
- The privilege level at which the handler runs
- Whether a stack switch is required

The kernel loads the base of the IDT into the `IDTR` register at boot.  
Other architectures have analogous structures (ARM VBAR, RISC-V `mtvec` / `stvec`, etc.).

---

## 3. What the Hardware Does on an Exception / Interrupt

Typical sequence (simplified x86-64):

1. **Complete or abort** the current instruction according to the exception type (precise exceptions restart or skip cleanly).
2. **Save minimal state** onto the (possibly new) stack:
   - `SS`, `RSP`, `RFLAGS`, `CS`, `RIP`
   - Error code (for some exceptions)
3. **Privilege / stack switch** if the handler runs at a higher privilege level:
   - Load the kernel stack pointer from the Task State Segment (TSS) / IST
4. **Load the new `CS:RIP`** from the IDT entry → execution continues in the kernel handler.

At this moment the processor is in kernel mode and the original user registers (apart from those already pushed) are still intact.

---

## 4. What the Kernel Handler Does

1. Save the remaining general-purpose registers (the “pt_regs” frame on Linux).
2. Identify the vector number / exception type.
3. For a **system call**: dispatch to the appropriate service routine.
4. For a **page fault**: call the memory-management code; it may allocate a page, load it from disk, or send a signal.
5. For a **device interrupt**: run the driver’s interrupt service routine (ISR), acknowledge the device, wake waiters.
6. Decide whether to return to the original process or to schedule a different one.

---

## 5. Returning to User Mode

The inverse path:

1. Restore the saved general-purpose registers.
2. Execute a privileged return instruction (`iretq` on x86-64, `eret` on ARM, etc.).
3. Hardware restores `RIP`, `CS`, `RFLAGS`, `RSP`, `SS` and lowers privilege.
4. Execution resumes at the instruction that was interrupted (or the next one, for traps such as syscalls).

---

## 6. Precise vs Imprecise Exceptions

- **Precise** – the saved program counter and register state correspond exactly to a clean boundary between instructions. Almost all modern OS-visible exceptions are precise.
- **Imprecise** – some older or specialised designs (especially certain floating-point or vector units) may report an exception after later instructions have already modified state. Much harder for the OS to handle.

---

## 7. Nested Interrupts & Interrupt Priority

Devices and exceptions have priorities. While a high-priority handler runs, lower-priority interrupts may be masked. Modern systems often use **message-signalled interrupts (MSI/MSI-X)** that carry a vector number in a memory write, avoiding shared interrupt lines.

---

## Key Take-aways

- The IDT (or equivalent) is the hardware’s jump table for all control transfers into the kernel.
- A stack switch and privilege raise are performed atomically by the processor.
- The kernel must save the full user context, do its work, then restore it with a privileged return instruction.
- Precise exceptions make the OS’s job feasible.

---

## Exercises

1. Why must the hardware switch stacks when entering the kernel from user mode?  
2. What would go wrong if an interrupt handler returned with an ordinary `ret` instead of `iretq`?  
3. A page fault occurs on a store. After the OS has allocated a physical page and updated the page table, where does execution resume?

**Answers**  
1. The user stack may be invalid, malicious, or not large enough; the kernel must run on a known-good stack.  
2. Privilege would not be lowered, flags would not be restored correctly, and the user stack pointer would be wrong.  
3. At the exact store instruction that faulted (it is re-executed and now succeeds).

---

*End of Deep Dive – Interrupts & Exceptions*
