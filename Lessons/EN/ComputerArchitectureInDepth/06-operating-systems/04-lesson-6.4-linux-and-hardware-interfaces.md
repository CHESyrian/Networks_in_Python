# Lesson 6.4 — Linux and Hardware Interfaces

**Module:** 6 – Operating Systems and Hardware Interaction  
**Chapter:** 25  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate → Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Describe the Linux process model as seen from user space.
2. Explain the purpose and typical contents of the `/proc` and `/sys` virtual file systems.
3. Outline how Linux manages virtual memory for a process (VMA, page faults, `mmap`).
4. State the role of file descriptors and the uniform “everything is a file” abstraction.
5. Understand memory-mapped I/O and the `mmap` system call.
6. List the main categories of device drivers and how they appear to user space.
7. Use common observability tools (`strace`, `ltrace`, `perf`) to examine system behaviour.

---

## Prerequisites

- Lessons 6.1–6.3
- Comfortable with system calls and virtual memory concepts

---

## 1. The Linux Process Model

From user space a Linux process is identified by a **PID** and possesses:

- A virtual address space
- A set of open file descriptors
- Signal handlers and pending signals
- Credentials (UID, GID, capabilities)
- A hierarchy of threads (tasks) that share the address space
- Resource limits and scheduling attributes

The kernel’s internal representation is the `task_struct`; most of the information that is useful for debugging and monitoring is exported through `/proc`.

---

## 2. The `/proc` and `/sys` File Systems

**`/proc`**  
A virtual file system that exposes process and kernel state as text files:

- `/proc/self/` or `/proc/<pid>/` — per-process information (maps, status, fd, \ldots)
- `/proc/cpuinfo`, `/proc/meminfo`, `/proc/interrupts`, \ldots — system-wide data

**`/sys` (sysfs)**  
A virtual file system that exposes the kernel’s device and driver model:

- Hierarchical view of buses, devices, drivers and classes
- Attributes that can be read or written to query or configure hardware and kernel subsystems

Both file systems are the primary stable interface for many monitoring and configuration tools.

---

## 3. Memory Management in Linux

Each process has a list of **Virtual Memory Areas (VMAs)** that describe contiguous ranges of virtual addresses and their properties (read/write/execute, private/shared, file-backed or anonymous).

- Demand paging: pages are allocated (or loaded from file) only when first touched, generating page faults.
- The kernel’s page-frame reclaim and the swap subsystem move pages between RAM and secondary storage under memory pressure.
- Huge pages, transparent huge pages and various NUMA policies further refine the picture on large systems.

---

## 4. File Descriptors and I/O

Linux (and Unix) present a remarkably uniform interface:

- Ordinary files
- Directories
- Devices
- Pipes and sockets
- Almost everything else

are accessed through **file descriptors** — small integers that the kernel maps to internal file objects.

The classic system calls `open` / `read` / `write` / `close` / `ioctl` therefore work for a wide variety of resources. Higher-level libraries and languages build on this abstraction.

---

## 5. `mmap` and Memory-Mapped I/O

The `mmap` system call maps a file (or an anonymous region) directly into a process’s address space.

Benefits:

- Random access without explicit `read`/`write` calls
- Sharing of read-only pages among processes
- Efficient implementation of dynamic linking and many caching strategies

Device drivers can also map hardware registers or DMA buffers into user space, giving high-performance applications direct access while the kernel retains control of protection and lifetime.

---

## 6. Device Drivers and Hardware Abstraction

Linux drivers fall into broad categories:

- **Character devices** — byte-stream oriented (terminals, some sensors)
- **Block devices** — fixed-size blocks (disks, SSDs)
- **Network interfaces** — packet oriented, visible through the networking stack
- **Other** — input, DRM/KMS graphics, etc.

User space normally interacts with drivers through:

- Device nodes under `/dev`
- sysfs attributes
- Netlink or other specialised sockets
- Higher-level libraries (libudev, libdrm, \ldots)

The driver model and the associated kobjects/ksets provide a consistent way to represent and manage the enormous variety of hardware Linux supports.

---

## 7. Observability Tools

| Tool     | Purpose |
|----------|---------|
| `strace` | Trace system calls and signals |
| `ltrace` | Trace dynamic library calls |
| `perf`   | Statistical profiling, hardware-counter sampling, tracing |
| `ftrace` | Kernel-internal function tracer |
| `bpftrace` / eBPF | Safe, programmable kernel and user-space tracing |
| `top` / `htop` / `ps` | Process and resource overview |

These tools are indispensable for understanding performance, diagnosing failures and verifying that a program interacts with the kernel as expected.

---

## 8. Hardware Information and System Diagnostics

Useful entry points:

- `/proc/cpuinfo`, `/proc/meminfo`, `/proc/interrupts`
- `/sys/class/`, `/sys/devices/`, `/sys/bus/`
- `dmesg` — kernel ring buffer
- `lscpu`, `lsblk`, `lspci`, `lsusb` — human-friendly summaries
- `udevadm` — device-event and attribute inspection

Together they give a complete picture of the hardware the kernel sees and the state of the running system.

---

## Key Terms

| Term            | Definition |
|-----------------|------------|
| `/proc`         | Virtual file system exposing process and kernel state |
| `/sys` (sysfs)  | Virtual file system exposing the device / driver model |
| VMA             | Virtual Memory Area — contiguous range of virtual addresses |
| File descriptor | Integer handle that refers to an open file-like object |
| `mmap`          | System call that maps files or anonymous memory into the address space |
| Character / block device | Classic Unix device categories |
| `strace` / `perf` | Primary tools for system-call tracing and performance analysis |

---

## Formative Exercises

### Exercise 1
What information can you obtain from `/proc/self/maps`?

**Answer**  
The layout of the calling process’s virtual address space: each mapped region with its start/end addresses, permissions, offset and backing file (if any).

### Exercise 2
Why is writing to a sysfs attribute often the preferred way to configure a kernel parameter at run time?

**Answer**  
It provides a uniform, scriptable, human-readable interface that does not require compiling a special program or loading a module solely for configuration.

### Exercise 3
A program uses `mmap` to map a large file. When is the actual disk I/O performed?

**Answer**  
On demand, when the program first touches each page (or when the kernel prefetches). The `mmap` call itself only establishes the mapping.

### Exercise 4 (deeper)
Why does `strace` show a large number of system calls even for a simple “Hello, world” program that only calls `printf`?

**Answer**  
The C library and dynamic linker perform many system calls on the program’s behalf: loading shared libraries, mapping pages, setting up thread-local storage, writing to the terminal, etc. `printf` ultimately results in a `write` system call, but a great deal of infrastructure surrounds it.

### Exercise 5 (deeper)
Explain the difference between a character device and a block device from the perspective of the Linux kernel’s I/O stack.

**Answer**  
Block devices are accessed through the block layer, which deals in fixed-size blocks, supports buffering, scheduling and request merging, and is used by file systems. Character devices are accessed through a simpler byte-stream interface and do not go through the block layer.

---

## Summary

- Linux exposes almost all interesting process and hardware state through virtual file systems (`/proc`, `/sys`) and the file-descriptor abstraction.
- Virtual memory is described by VMAs; demand paging and `mmap` are central mechanisms.
- Device drivers implement the kernel’s hardware abstraction and are visible to user space through device nodes and sysfs.
- Tools such as `strace` and `perf` make the interaction between user programs and the kernel observable and measurable.

---

## Checkpoint 6 — Operating Systems and Hardware Interaction

Before proceeding to the final module, confirm that you can:

1. Explain kernel versus user space and the role of system calls.  
2. Describe process states, threads, context switching and the need for synchronisation.  
3. Outline the boot sequence from firmware to a login prompt.  
4. Navigate `/proc` and `/sys` and use basic observability tools to examine a running system.

---

## Next Module

**Module 7 — Advanced Topics and System Integration**  
We examine performance metrics and parallel computing, the relationship between architecture and security, and finally bring all the pieces together in an end-to-end view of a running program.

---

*End of Lesson 6.4*
