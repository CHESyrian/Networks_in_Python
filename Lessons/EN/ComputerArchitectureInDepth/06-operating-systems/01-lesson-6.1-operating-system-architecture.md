# Lesson 6.1 — Operating System Architecture

**Module:** 6 – Operating Systems and Hardware Interaction  
**Chapter:** 22  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. State the primary responsibilities of an operating system.
2. Explain the distinction between kernel space and user space and the notion of privilege levels.
3. Describe what a system call is and why it is required.
4. Outline how interrupts and exceptions transfer control to the kernel.
5. Distinguish kernel modules and device drivers from ordinary user programs.
6. Understand the basic idea of hardware abstraction provided by the OS.

---

## Prerequisites

- Modules 1–5 completed
- Understanding of privilege, exceptions and memory protection from earlier chapters

---

## 1. The Role of an Operating System

An **operating system (OS)** is the layer of system software that:

- Manages physical resources (CPU, memory, storage, devices)
- Provides a stable, abstract interface to those resources for applications
- Isolates processes from one another and from the hardware
- Enforces security and protection policies
- Offers common services (file systems, networking, inter-process communication)

Without an OS every application would have to contain its own code for scheduling, device control, memory allocation and protection — an impractical and unsafe situation.

---

## 2. Kernel Space and User Space

Modern processors provide at least two privilege levels:

- **Kernel mode** (supervisor / ring 0) — full access to all instructions, all memory and all hardware
- **User mode** (ring 3) — restricted: certain instructions are forbidden, and memory accesses are checked against the page tables

![User space vs Kernel space](../diagrams/22-user-kernel.png)

The **kernel** is the part of the OS that runs permanently in kernel mode. User applications and most libraries run in user mode. Crossing the boundary is possible only through controlled mechanisms (system calls, exceptions, interrupts).

This separation is the foundation of process isolation and system integrity.

---

## 3. System Calls

A **system call** is the deliberate, controlled transition from user mode to kernel mode that a process uses to request a service:

- File operations (`open`, `read`, `write`, `close`)
- Process management (`fork`, `exec`, `wait`, `exit`)
- Memory management (`mmap`, `brk`)
- Networking, timing, security, \ldots

Typical sequence:

1. The user-space library (e.g. glibc) places arguments in the registers prescribed by the ABI and executes a special instruction (`syscall` on x86-64, `svc` on ARM64).
2. The processor raises privilege, switches to the kernel stack, and transfers control to the system-call entry point.
3. The kernel validates arguments, performs the requested work, and places a return value in a register.
4. A return-from-system-call instruction restores user mode and resumes the user program.

System calls are the only legitimate way for ordinary code to obtain kernel services.

---

## 4. Interrupts and Exceptions

**Interrupts** are asynchronous signals from hardware devices (timer, disk, network card, \ldots) that indicate an event needing attention.

**Exceptions** (also called synchronous interrupts or traps) are caused by the execution of an instruction (page fault, divide-by-zero, illegal opcode, system-call instruction, \ldots).

In both cases the processor:

1. Saves enough state to resume the interrupted context later
2. Raises privilege if necessary
3. Transfers control to a handler registered by the kernel

After the handler finishes, the kernel may resume the original process, schedule a different process, or terminate the offending process.

---

## 5. Privilege Levels and CPU Modes

x86-64 historically offered four rings; in practice only ring 0 (kernel) and ring 3 (user) are used by mainstream operating systems. ARM and RISC-V provide analogous exception levels or privilege modes.

Additional mechanisms (SMEP, SMAP, PXN, \ldots) further restrict what kernel code may do with user-space addresses, reducing the impact of certain classes of vulnerability.

---

## 6. Kernel Modules and Device Drivers

A **device driver** is the kernel code that understands a particular hardware device and presents a uniform interface to the rest of the kernel (and ultimately to user space).

**Loadable kernel modules** allow drivers and other kernel functionality to be added or removed at run time without rebuilding the whole kernel. They still execute with full kernel privilege and must therefore be treated with the same care as the rest of the kernel.

---

## Key Terms

| Term            | Definition |
|-----------------|------------|
| Kernel          | Core of the OS that runs in privileged mode |
| User space      | Address space and privilege level of ordinary processes |
| System call     | Controlled entry point from user mode into the kernel |
| Interrupt       | Asynchronous hardware signal |
| Exception / trap| Synchronous control transfer caused by an instruction |
| Device driver   | Kernel component that manages a hardware device |
| Kernel module   | Dynamically loadable piece of kernel code |

---

## Formative Exercises

### Exercise 1
Why cannot an ordinary user program execute the privileged instruction that disables interrupts?

**Answer**  
The processor checks the current privilege level; the instruction is legal only in kernel mode. An attempt from user mode raises an exception.

### Exercise 2
What is the essential difference between a system call and an ordinary function call?

**Answer**  
A system call changes privilege level, switches address-space context (kernel page tables / kernel stack), and enters the kernel; an ordinary function call stays in the same privilege level and address space.

### Exercise 3
Give two examples of events that cause exceptions and two that cause interrupts.

**Answer**  
Exceptions: page fault, illegal instruction, division by zero, system-call instruction.  
Interrupts: timer tick, disk completion, network packet arrival, keyboard press.

### Exercise 4 (deeper)
Why do operating systems go to great lengths to keep the trusted computing base (the kernel) as small and well-audited as possible?

**Answer**  
Any bug or vulnerability in kernel mode can compromise the entire system, including every process and all data. Reducing the amount of code that runs with full privilege reduces the attack surface and the amount of code that must be certified or reviewed.

### Exercise 5 (deeper)
A user program executes the `syscall` instruction. List the major steps the hardware and kernel perform before the corresponding service routine begins executing.

**Answer**  
Hardware: save user RIP/RSP (or equivalent), switch to kernel stack, raise privilege, load the system-call entry point.  
Kernel: save remaining user registers, identify the requested system-call number, validate arguments, then dispatch to the appropriate service routine.

---

## Summary

- The operating system manages resources, provides abstraction and enforces isolation.
- Kernel mode versus user mode is the fundamental hardware-enforced boundary.
- System calls are the controlled gateway for user requests; interrupts and exceptions transfer control asynchronously or synchronously into the kernel.
- Drivers and modules extend the kernel’s ability to manage hardware while still running with full privilege.

---

## Next Lesson

**Lesson 6.2 — Processes and Concurrency**  
We examine what a process is, how processes are created and scheduled, the notion of threads, and the basic mechanisms of synchronisation.

---

*End of Lesson 6.1*
