# Deep Dive — PCIe & Modern I/O

**Expands:** Lessons 4.4 and 6.4  
**Estimated time:** 45–60 minutes  

---

## Goal

Replace the simple “device – interrupt – DMA” picture with a slightly more accurate view of how a modern peripheral actually talks to the CPU and to memory.

---

## 1. From Shared Buses to Point-to-Point Links

Older systems used shared parallel buses (PCI, ISA).  
Modern systems use **PCI Express (PCIe)** – a high-speed serial, point-to-point, packet-based interconnect.

Each device has its own link to a root complex (or to a switch).  
Links are bidirectional and composed of 1, 4, 8 or 16 lanes (x1, x4, x8, x16).

---

## 2. Packet-Based Transactions

Communication is carried by **Transaction Layer Packets (TLPs)**:

- Memory Read / Memory Write  
- Configuration Read / Write  
- Completions (for reads)  
- Messages (interrupts, errors, \ldots)

A device that wants to read host memory sends a Memory Read TLP; the completion comes back later with the data.  
This is the modern realisation of DMA.

---

## 3. Message-Signalled Interrupts (MSI / MSI-X)

Instead of raising a dedicated interrupt wire, a device writes a special message to a host address.  
That write is turned into an interrupt by the chipset / root complex.

Advantages:

- No shared interrupt lines  
- Many independent vectors per device (MSI-X)  
- Better scaling on multi-core systems  

---

## 4. Role of the IOMMU

When a device performs DMA it supplies **addresses**.  
Without an IOMMU those are physical addresses – a malicious or buggy device could read or write any memory.

An **IOMMU** (Intel VT-d, AMD-Vi, ARM SMMU) translates and checks every DMA address, exactly as the MMU does for CPU accesses.  
The OS programs the IOMMU with the set of pages the device is allowed to touch.

---

## 5. What a Driver Actually Does (simplified)

1. Allocate DMA-capable buffers (and map them through the IOMMU if present).  
2. Write device registers (memory-mapped I/O) to describe the buffer addresses and to start the transfer.  
3. The device issues TLPs autonomously.  
4. On completion the device sends an MSI; the driver’s interrupt handler wakes the waiting process.  
5. Unmap / free the buffers.

The old “CPU programs the DMA controller” picture is still roughly true, but the “DMA controller” is now integrated into the device itself and talks PCIe.

---

## 6. Relationship to the Rest of the Hierarchy

- MMIO registers appear in the CPU’s physical address space (and therefore can be cached or uncached according to page attributes).  
- DMA traffic competes for memory bandwidth with the cores.  
- Peer-to-peer DMA (GPU ↔ NIC, GPU ↔ SSD) can avoid host memory entirely on some platforms.

---

## Exercises

1. Why is a point-to-point serial link preferred over a shared parallel bus at high speeds?  
2. What attack does an IOMMU prevent?  
3. How does MSI-X improve interrupt handling on a multi-core system compared with a single shared interrupt line?

**Answers**  
1. Shared parallel buses suffer from electrical contention, limited frequency, and the need for arbitration; serial point-to-point links scale in frequency and width more easily.  
2. Arbitrary physical-memory access by a malicious or buggy DMA-capable device.  
3. Each vector can be steered to a different core, reducing contention and improving locality of interrupt handling.

---

*End of Deep Dive – PCIe & Modern I/O*
