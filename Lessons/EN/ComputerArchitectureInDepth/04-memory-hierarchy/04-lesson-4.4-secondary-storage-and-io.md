# Lesson 4.4 — Secondary Storage and I/O

**Module:** 4 – Memory Hierarchy and Storage  
**Chapter:** 17  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Contrast the characteristics of HDDs and SSDs / flash memory.
2. Explain the basic organisation of NAND flash and why it differs from DRAM.
3. Describe the three classic I/O methods: programmed I/O, interrupt-driven I/O, and Direct Memory Access (DMA).
4. Outline the role of device controllers and I/O buses.
5. Appreciate how I/O fits into the overall memory hierarchy and the processor’s view of the system.

---

## Prerequisites

- Lessons 4.1–4.3
- Basic understanding of interrupts (will be revisited in Module 6)

---

## 1. HDD and SSD Fundamentals

**Hard-Disk Drives (HDDs)**

- Magnetic storage on rotating platters
- Mechanical seek time + rotational latency dominate access time (milliseconds)
- High sequential bandwidth once the head is in position
- Low cost per bit; still used for bulk cold storage

**Solid-State Drives (SSDs)**

- Based on NAND flash memory
- No moving parts → much lower latency and higher random-I/O performance
- Higher cost per bit than HDDs, but the gap has narrowed
- Dominant for operating-system volumes, databases and most consumer storage

Both appear to the operating system as block devices that transfer data in units of sectors or pages (typically 4 KiB or larger).

---

## 2. Flash Memory and NAND Cells

NAND flash stores information as charge in floating-gate or charge-trap transistors.

Important constraints that do not exist for DRAM:

- **Erase-before-write** — a cell must be erased (in large erase blocks) before it can be programmed again.
- Limited **program/erase endurance** (thousands to hundreds of thousands of cycles).
- Reads are relatively fast; writes and erases are slower and must be managed carefully.

Because of these constraints an SSD contains a sophisticated **flash translation layer (FTL)** that:

- Maps logical block addresses to physical flash pages
- Performs wear levelling
- Manages garbage collection and over-provisioning

The FTL is one reason SSDs appear as ordinary block devices while internally behaving very differently from disks or DRAM.

---

## 3. Storage Controllers

A storage controller (SATA, NVMe, SAS, \ldots) sits between the host and the storage medium. It:

- Translates host commands into medium-specific operations
- Manages queues of outstanding requests
- Performs error correction and, for SSDs, interacts with the FTL
- Exposes a register interface or a command-queue interface to the host driver

NVMe (Non-Volatile Memory Express) was designed specifically for low-latency flash and supports deep queues and high parallelism over PCIe.

---

## 4. I/O Devices and Controllers

Any peripheral (network card, keyboard, GPU, storage controller, \ldots) is interfaced through a **device controller** that presents a set of registers or a shared-memory command interface to the CPU.

The CPU can communicate with a device in three classic ways.

---

## 5. Programmed I/O

The processor executes explicit load and store instructions to the device’s registers (or to memory-mapped I/O addresses).

- Simple to implement
- The CPU spends its time polling or waiting for the device
- Acceptable only for very short, infrequent transfers

---

## 6. Interrupt-Driven I/O

The processor starts a transfer and then continues with other work. When the device completes (or needs attention) it raises an **interrupt**.

- The CPU is free to perform useful work while the device is busy
- Interrupt latency and the cost of context switching become important
- Still requires the CPU to move the data itself (unless combined with DMA)

---

## 7. Direct Memory Access (DMA)

A **DMA controller** (or the device itself) is given permission to transfer data directly between the device and main memory without continuous CPU involvement.

Typical sequence:

1. CPU programs the DMA engine (source, destination, length, direction).
2. DMA engine performs the transfer, possibly generating cache-coherence traffic.
3. When finished, the DMA engine interrupts the CPU.

DMA is essential for high-bandwidth devices (network, storage, GPU). Modern systems use sophisticated IOMMUs to protect memory from misbehaving devices and to support virtualisation.

---

## 8. I/O Buses and Device Communication

Historically a single shared bus connected all devices. Contemporary systems use a hierarchy of interconnects:

- On-chip networks / rings / meshes for cores and caches
- High-speed point-to-point links (PCIe, Infinity Fabric, NVLink, \ldots)
- Memory channels dedicated to DRAM

The processor sees memory-mapped registers, DMA descriptors, and interrupt lines (or message-signalled interrupts). The operating system’s device drivers hide this complexity behind a uniform block or character-device interface.

---

## Key Terms

| Term              | Definition |
|-------------------|------------|
| HDD               | Magnetic rotating disk storage |
| SSD / NAND flash  | Solid-state storage based on floating-gate cells |
| FTL               | Flash Translation Layer that hides flash constraints |
| Programmed I/O    | CPU moves data by explicit loads/stores to device registers |
| Interrupt-driven I/O | Device signals completion; CPU is free in the meantime |
| DMA               | Direct Memory Access — device transfers data without continuous CPU help |
| Device controller | Hardware that presents a register or queue interface to the CPU |

---

## Formative Exercises

### Exercise 1
Why is random-read latency on an SSD typically two orders of magnitude better than on a mechanical HDD?

**Answer**  
An SSD has no mechanical seek or rotational delay; the limiting factors are electronic (flash read time, controller, interface). An HDD must physically move a head and wait for the platter to rotate.

### Exercise 2
What is the principal reason a flash page cannot be overwritten in place?

**Answer**  
NAND flash requires an erase operation before a cell can be programmed again, and erases occur at the granularity of large erase blocks, not individual pages.

### Exercise 3
A network interface card is receiving packets at 10 Gb/s. Why is programmed I/O inadequate and DMA essential?

**Answer**  
At that rate the CPU would spend essentially all of its time copying data and would have no cycles left for useful work. DMA lets the NIC place packets directly into memory; the CPU only handles higher-level protocol processing.

### Exercise 4 (deeper)
Modern operating systems use *interrupt coalescing* or *polling* (NAPI, busy-polling) for high-speed networking. What trade-off are they making?

**Answer**  
They trade increased latency (or CPU time spent polling) for reduced interrupt rate and better cache behaviour, which improves overall throughput under heavy load.

### Exercise 5 (deeper)
Why does a system with an IOMMU provide stronger isolation than a system in which devices perform DMA with physical addresses?

**Answer**  
The IOMMU translates and checks every DMA address, so a malicious or buggy device can only access the pages the operating system has explicitly mapped for it. Without an IOMMU a device that can generate arbitrary physical addresses can read or write any location in memory.

---

## Summary

- Secondary storage (HDD and especially SSD) extends the memory hierarchy with large, non-volatile capacity.
- Flash has unique constraints that are hidden by a translation layer.
- Programmed I/O, interrupts and DMA form a progression of increasing autonomy for the device and decreasing CPU involvement.
- Device controllers and modern interconnects present a structured interface that the operating system and drivers manage.

---

## Checkpoint 4 — Memory Hierarchy and Storage

Before leaving this module, confirm that you can:

1. Explain why a memory hierarchy is necessary and how locality makes it effective.  
2. Describe direct-mapped and set-associative caches, hits/misses and write policies.  
3. Walk through virtual-address translation, the role of the TLB, and the handling of a page fault.  
4. Contrast programmed I/O, interrupt-driven I/O and DMA, and state when each is appropriate.

---

## Next Module

**Module 5 — Low-Level Programming and Machine Code**  
We connect the hardware view we have built to the software that runs on it: compilers, assembly language, the C abstract machine, and the tools used to inspect and debug binaries.

---

*End of Lesson 4.4*
