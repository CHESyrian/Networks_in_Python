# Privilege Levels & Protection Rings

**Supports:** Lesson 6.1 – Operating System Architecture, Lesson 6.4, Deep Dive 07

---

## 1. Classic four-ring model (x86 historical)

| Ring | Typical use               | Privilege |
|------|---------------------------|-----------|
| 0    | Kernel / hypervisor       | Highest   |
| 1    | Device drivers (rare)     |           |
| 2    | Device drivers (rare)     |           |
| 3    | User applications         | Lowest    |

Modern general-purpose operating systems on x86-64 almost always use only **Ring 0** (kernel) and **Ring 3** (user). Rings 1 and 2 are largely unused.

---

## 2. RISC-V privilege modes

| Mode | Name       | Typical software                     |
|------|------------|--------------------------------------|
| M    | Machine    | Firmware, boot loader, secure monitor|
| S    | Supervisor | Operating-system kernel              |
| U    | User       | Applications                         |

Hypervisor extensions add HS (hypervisor-extended supervisor) and VS/VU modes for virtualization.

---

## 3. ARM (AArch64) exception levels

| Level | Typical use              |
|-------|--------------------------|
| EL3   | Secure monitor           |
| EL2   | Hypervisor               |
| EL1   | Operating-system kernel  |
| EL0   | User applications        |

---

## 4. What changes with privilege

| Resource / operation            | User mode | Privileged mode |
|---------------------------------|-----------|-----------------|
| Arbitrary physical memory       | No        | Yes             |
| Privileged instructions         | Trap      | Allowed         |
| Interrupt / exception handling  | No        | Yes             |
| Direct device-register access   | No*       | Yes             |
| Page-table base register        | Read-only or inaccessible | Read/write |

\*Devices may be mapped into user space under controlled conditions (e.g. via `mmap` of a device file), but the mapping itself is established by the kernel.

---

## 5. Transitions

- **User → Kernel**: system call (`syscall` / `ecall` / `svc`), interrupt, or exception.
- **Kernel → User**: return-from-exception instruction (`iret`, `sret`, `eret`, …).
- The hardware atomically changes the privilege level and restores the user program counter and register state.

---

## 6. Why the separation exists

1. **Isolation** — a buggy or malicious application cannot corrupt kernel memory or other processes.
2. **Controlled sharing** — the kernel mediates access to hardware and shared resources.
3. **Security foundation** — process isolation, containers and secure-boot chains all rest on privilege separation enforced by the CPU.

---

## 7. Quick practice

1. On modern x86-64 Linux, which two rings are actually used?
2. What RISC-V mode does the operating-system kernel normally run in?
3. Name three events that cause a transition from user mode to kernel mode.
4. Why can an ordinary application not execute a privileged instruction?

<details>
<summary>Answers</summary>

1. Ring 0 (kernel) and Ring 3 (user).
2. Supervisor (S) mode.
3. System call, interrupt, exception (e.g. page fault, illegal instruction).
4. The CPU hardware traps the attempt and transfers control to the kernel; the instruction is never executed in user mode.

</details>
