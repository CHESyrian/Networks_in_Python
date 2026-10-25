# Lesson 6.3 — Boot Process and System Initialization

**Module:** 6 – Operating Systems and Hardware Interaction  
**Chapter:** 24  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Describe the sequence of events from power-on to a running user environment.
2. Explain the roles of UEFI (or BIOS), the bootloader, the kernel and the initial user-space process.
3. Outline what the kernel does during its early initialisation.
4. State the purpose of an initramfs and of a modern init system (systemd).
5. Understand how devices are discovered and how control reaches a login prompt.

---

## Prerequisites

- Lessons 6.1 and 6.2
- Basic knowledge of secondary storage and file systems

---

## 1. Power-On and Hardware Initialization

When power is applied:

1. The CPU begins execution at a fixed reset vector (architecture-specific).
2. Firmware (UEFI or legacy BIOS) runs from non-volatile memory.
3. Firmware initialises critical hardware (memory controller, basic devices), performs a power-on self-test, and builds a description of the system (memory map, ACPI tables, device inventory).

At this stage there is still no operating system; the machine is under the exclusive control of firmware.

---

## 2. BIOS and UEFI

**Legacy BIOS**  
- Simple 16-bit interface  
- Limited understanding of large disks and modern hardware  
- Still present for compatibility on many systems  

**UEFI (Unified Extensible Firmware Interface)**  
- Modern replacement  
- 32/64-bit, richer services, graphical drivers possible  
- Secure Boot capability  
- Standardised boot services and runtime services  

UEFI locates a bootloader (usually on an EFI System Partition) and transfers control to it.

---

## 3. Bootloaders

A **bootloader** (GRUB, systemd-boot, iBoot, \ldots) has the job of:

- Presenting a boot menu if required
- Loading the kernel image and any associated initramfs into memory
- Passing a command line and the memory/firmware information to the kernel
- Jumping to the kernel’s entry point

Bootloaders themselves may be multi-stage; the first stage is small enough to be loaded by firmware, later stages can be larger and more capable.

---

## 4. Loading the Kernel

The kernel image (typically compressed) is loaded into memory together with an optional **initial RAM filesystem (initramfs)**.

The bootloader then transfers control to the kernel’s architecture-specific entry code, which:

- Sets up an early stack and a minimal page table
- Clears BSS
- Performs architecture-specific CPU and memory initialisation
- Unpacks the initramfs if present
- Calls the architecture-independent `start_kernel` (or equivalent)

---

## 5. Initial RAM Filesystem (initramfs)

The initramfs is a small compressed archive that contains:

- Essential device drivers (storage controllers, file-system modules)
- Early user-space utilities needed to mount the real root file system
- Scripts that decide *how* to mount the root (local disk, LVM, network, encrypted volumes, \ldots)

Once the real root is mounted, the kernel switches to it (`pivot_root` / `switch_root`) and discards the initramfs.

---

## 6. Linux Init Systems and systemd

After the kernel has finished its own initialisation it starts the first user-space process (PID 1). On modern Linux distributions this is usually **systemd**.

systemd (or another init system) is responsible for:

- Mounting remaining file systems
- Starting system services in dependency order
- Launching login managers, network configuration, etc.
- Reaping orphaned processes and handling system shutdown

![Simplified boot sequence](../diagrams/24-boot-sequence.png)

---

## 7. Device Discovery and Initialization

During boot and later at run time the kernel:

- Enumerates buses (PCI, USB, \ldots)
- Matches discovered devices against registered drivers
- Instantiates driver data structures and registers the devices with the appropriate subsystems (block, network, input, \ldots)

User space learns about devices through udev (or equivalent), which creates device nodes under `/dev` and can run helper programs when devices appear or disappear.

---

## 8. From Boot to User Login

A typical sequence ends with:

1. A display manager or `getty` process waiting for a login
2. Successful authentication
3. Creation of a user session (shell, desktop environment, \ldots)

At that point the system is fully multi-user and ready for ordinary work.

---

## Key Terms

| Term          | Definition |
|---------------|------------|
| UEFI / BIOS   | Firmware that runs first after power-on |
| Bootloader    | Program that loads the kernel and transfers control to it |
| Initramfs     | Early RAM-based root file system used to mount the real root |
| Init system   | First user-space process (PID 1) that starts services |
| systemd       | Dominant init system on modern Linux distributions |
| udev          | User-space device manager that reacts to kernel device events |

---

## Formative Exercises

### Exercise 1
Why is a bootloader still required even though UEFI is far more capable than legacy BIOS?

**Answer**  
UEFI knows how to load an EFI executable, but the policies for choosing which kernel to boot, how to present a menu, how to pass complex command lines, and how to support multiple operating systems are still handled by a dedicated bootloader.

### Exercise 2
What problem does an initramfs solve that would be awkward to solve with a statically linked kernel alone?

**Answer**  
It allows the kernel to load the exact drivers and tools needed to reach the real root file system (for example, modules for a particular storage controller or for decrypting an encrypted volume) without baking every possible driver into the kernel image.

### Exercise 3
Why must the first user-space process (PID 1) never exit?

**Answer**  
The kernel panics (or otherwise takes emergency action) if PID 1 terminates, because that process is responsible for reaping orphans and for orchestrating orderly system shutdown.

### Exercise 4 (deeper)
Secure Boot verifies a cryptographic signature on the bootloader (and potentially on the kernel). What attack does this primarily prevent?

**Answer**  
It prevents an attacker who can write to the boot media from substituting a malicious bootloader or kernel that would run with full control of the machine before any OS security mechanisms are active.

### Exercise 5 (deeper)
Explain the difference between the role of the bootloader and the role of the init system.

**Answer**  
The bootloader runs before the kernel and is responsible only for loading the kernel (and initramfs) into memory and starting it. The init system runs after the kernel has taken control of the machine and is responsible for bringing up user-space services and the rest of the operating environment.

---

## Summary

- Boot is a staged hand-off: firmware → bootloader → kernel → initramfs → real root → init system → user sessions.
- UEFI and modern bootloaders provide a flexible, optionally secure foundation.
- The kernel’s early code sets up memory management and device infrastructure; the init system then starts the user-space world.
- Device discovery continues both during boot and at run time through the driver model and udev.

---

## Next Lesson

**Lesson 6.4 — Linux and Hardware Interfaces**  
We examine the concrete interfaces Linux provides for observing and controlling the system: `/proc`, `/sys`, file descriptors, `mmap`, device drivers, and common observability tools.

---

*End of Lesson 6.3*
