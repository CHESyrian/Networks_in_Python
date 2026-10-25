# Lesson 1.1 — Introduction to Computer Systems

**Module:** 1 – Foundations of Computing  
**Chapter:** 1  
**Estimated Time:** 120–150 minutes  
**Level:** Beginner  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Define a computer system rigorously and list its essential components.
2. Distinguish hardware, software, and firmware with precise criteria.
3. Explain the stored-program concept, its historical origin, and its consequences.
4. Compare the pure Von Neumann and pure Harvard architectures, and describe how modern CPUs combine ideas from both.
5. Describe the main abstraction layers of a modern computer system and explain why layering is essential for engineering large systems.
6. Identify the Von Neumann bottleneck and its practical implications.

---

## Prerequisites

- Basic secondary-school mathematics
- Familiarity with everyday computers (phones, laptops) as a user
- No prior programming or electronics knowledge required

---

## 1. What Is a Computer System?

A **computer system** is an organised collection of hardware and software that together accept information, process it according to a set of instructions, produce results, and store both data and instructions for later use.

At the most abstract level we can describe any computer with the classic **Input–Process–Output** model, extended by storage:

![Input-Process-Output + Storage model](../diagrams/01-ipo-storage.png)

**Why storage is essential**  
Without storage a machine could only react to the present moment. Storage allows:

- Programs themselves to be kept and reused
- Intermediate results to be held while complex calculations proceed
- Data to persist across power cycles (when non-volatile storage is used)

Modern computer systems range from tiny 8-bit microcontrollers inside a toaster to multi-rack supercomputers. Despite enormous differences in size, speed and energy consumption, they all rest on the same fundamental principles introduced in this lesson.

---

## 2. Hardware, Software, and Firmware

### Hardware

**Hardware** is every physical component of the system — anything that occupies space and can (in principle) be touched:

- Processor (CPU or microcontroller)
- Memory chips (DRAM, SRAM)
- Storage devices (SSD, HDD, eMMC, flash)
- Motherboard, buses, power supply, cooling
- Input devices (keyboard, sensors, network interface)
- Output devices (display, motors, network interface)

Hardware is characterised by physical laws: voltage levels, switching speeds, thermal limits, and manufacturing cost.

### Software

**Software** is the set of instructions and data that direct the hardware. It is intangible; it exists only as patterns of bits stored in memory or on disk.

Categories of software include:

- System software (operating systems, device drivers, firmware loaders)
- Application software (browsers, games, scientific codes)
- Middleware and libraries

Software can be changed without altering the physical machine. This is the source of the computer’s extraordinary flexibility.

### Firmware

**Firmware** occupies a middle ground. It is software that is:

- Stored in non-volatile memory (ROM, flash, EEPROM)
- Tightly coupled to a particular piece of hardware
- Usually present from the moment power is applied
- Updated infrequently compared with ordinary software

Classic examples:

- BIOS / UEFI on a PC
- The microcode or control store inside a complex CPU
- The program that runs on a disk controller or a network interface card
- The bootloader of a microcontroller

| Characteristic       | Hardware          | Firmware                  | Software                |
|----------------------|-------------------|---------------------------|-------------------------|
| Physical existence   | Yes               | No                        | No                      |
| Ease of change       | Requires tools    | Difficult / rare          | Easy / frequent         |
| Binding to hardware  | Is the hardware   | Very tight                | Loose                   |
| Typical examples     | CPU, RAM, SSD     | BIOS/UEFI, device FW      | OS, applications        |

---

## 3. The Stored-Program Concept

Before the mid-1940s most calculating machines were programmed by physical means: plug-boards, switches, or punched paper tape that was not treated as ordinary data.

The **stored-program concept**, articulated most clearly in the 1945 EDVAC report associated with John von Neumann, states that:

> Both the instructions that control the machine and the data those instructions operate upon shall be stored in the same memory, encoded in the same form (binary numbers).

**Consequences of the stored-program idea**

1. A new program can be loaded simply by writing different numbers into memory — no rewiring is required.
2. Programs can be treated as data: compilers, loaders, operating systems and debuggers all rely on this.
3. In principle a program can modify its own instructions (self-modifying code). While once common, it is now rare and usually discouraged because it complicates reasoning and security.
4. The same hardware can run an unlimited variety of programs.

Virtually every general-purpose computer built since the late 1940s is a stored-program computer.

---

## 4. The Von Neumann Architecture

The classic **Von Neumann architecture** organises a computer around five main elements:

1. A **Central Processing Unit (CPU)** containing an Arithmetic Logic Unit (ALU), a Control Unit, and a set of registers.
2. A single **main memory** that holds both instructions and data.
3. **Input** mechanisms.
4. **Output** mechanisms.
5. A **system bus** (or set of buses) that interconnects the above.

![Von Neumann Architecture](../diagrams/02-von-neumann.png)

**The Von Neumann bottleneck**  
Because instructions and data share the same memory and typically the same bus, the CPU cannot fetch an instruction and a data word in the same cycle (in the pure single-bus design). This shared pathway is known as the **Von Neumann bottleneck** and remains a fundamental performance limit that later techniques (caches, separate instruction/data caches, prefetching, etc.) try to mitigate.

---

## 5. The Harvard Architecture

The **Harvard architecture** separates instruction storage from data storage and provides independent pathways for each:

![Harvard Architecture](../diagrams/03-harvard.png)

**Advantages**

- An instruction can be fetched at the same time that a data operand is read or written → higher throughput.
- Instruction memory can be made read-only, which is both safer and often faster.

**Disadvantages**

- Two memories and two buses increase cost and pin count.
- Treating code as data becomes more awkward.

**Modern reality**  
Almost all general-purpose processors (x86-64, ARM Cortex-A, RISC-V, etc.) present a single address space to the programmer (Von Neumann view) but internally employ separate instruction and data caches or even separate L1 memories. This hybrid is often called a **modified Harvard architecture**. Pure Harvard designs remain common in microcontrollers and digital-signal processors.

---

## 6. The Computer System Abstraction Layers

Large systems are only manageable because they are organised as a stack of **abstraction layers**. Each layer provides a clean interface to the layer above it and hides the complexity of the layers below.

![Abstraction Layers](../diagrams/04-abstraction-layers.png)

| Layer                        | What it hides / provides                                      |
|------------------------------|---------------------------------------------------------------|
| Application programs         | User-facing functionality                                     |
| High-level languages & libs  | Machine details, memory management helpers                    |
| Operating system             | Hardware resources, protection, scheduling                    |
| Instruction Set Architecture | Exact binary encoding of instructions and registers           |
| Microarchitecture            | Pipeline, caches, branch predictors, execution units          |
| Digital logic                | How registers and ALUs are built from gates                   |
| Transistors & physics        | Electrical behaviour of silicon                               |

An application programmer does not need to know the transistor layout of the CPU; a CPU designer does not need to know the chemical details of silicon doping. This separation of concerns is one of the most powerful engineering principles in computing.

---

## Key Terms

| Term                       | Definition |
|----------------------------|------------|
| Computer system            | Hardware + software organised to process information |
| Hardware                   | Physical components of a computer |
| Software                   | Instructions and data that direct the hardware |
| Firmware                   | Software stored in non-volatile memory and tightly bound to hardware |
| Stored-program concept     | Instructions and data share the same memory and representation |
| Von Neumann architecture   | Single memory and bus for both instructions and data |
| Harvard architecture       | Separate memories and buses for instructions and data |
| Modified Harvard           | Programmer sees one address space; hardware has separate I/D paths |
| Abstraction layer          | A level that hides lower-level complexity from higher levels |
| Von Neumann bottleneck     | Performance limit caused by sharing one pathway for instructions and data |

---

## Formative Exercises

### Exercise 1
Classify each item as hardware, software or firmware. Justify briefly.

1. The Linux kernel  
2. A mechanical hard-disk actuator arm  
3. The code that runs when a Wi-Fi chip first receives power  
4. A Python script that analyses CSV files  
5. The silicon die of a CPU  
6. The UEFI firmware of a laptop  

**Answers**  
1. Software (system software)  
2. Hardware  
3. Firmware  
4. Software (application)  
5. Hardware  
6. Firmware  

### Exercise 2
Why does the stored-program concept make a computer more flexible than a machine programmed by rewiring or plug-boards?

**Answer**  
A new program is loaded simply by writing different binary values into memory. No physical alteration of the machine is required, so the same hardware can perform an unlimited variety of tasks.

### Exercise 3
A pure Harvard-architecture processor can, in one cycle, fetch an instruction and also read a data operand. A pure single-bus Von Neumann processor cannot. Explain the physical reason.

**Answer**  
Harvard provides two independent memory systems and two independent buses, so the two accesses can occur simultaneously. Von Neumann has only one memory and (classically) one bus, therefore only one access can take place at a time.

### Exercise 4
List the abstraction layers from the lowest (closest to physics) to the highest (closest to the end user).

**Answer**  
Transistors & semiconductor physics → Digital logic → Microarchitecture → ISA → Operating system → High-level languages & libraries → Application programs  

### Exercise 5 (deeper)
Modern high-performance CPUs are often described as “modified Harvard”. What does the programmer see, and what does the hardware actually do? Why is this combination attractive?

**Answer**  
The programmer sees a single flat address space (Von Neumann view), which simplifies programming and allows code to be treated as data when necessary. Internally the hardware maintains separate instruction and data caches (or even separate L1 memories), recovering most of the bandwidth advantage of the Harvard design. The combination therefore gives both programming convenience and higher performance.

---

## Summary

- A computer system processes information under the control of stored instructions.
- Hardware is physical; software is the intangible instructions; firmware is software that lives in non-volatile memory and is tightly bound to hardware.
- The stored-program concept is the foundation of all modern general-purpose computers.
- Pure Von Neumann architecture shares memory and bus between instructions and data; pure Harvard separates them. Contemporary processors usually present a Von Neumann interface while using Harvard-like internal structures.
- Abstraction layers allow engineers to manage complexity by hiding lower-level details.

---

## Further Exploration

- Look up the original 1945 EDVAC report (or a modern summary) and note how clearly the stored-program idea is already stated.
- Examine the documentation of a modern microcontroller (e.g. ARM Cortex-M) and identify whether it is described as Harvard, Von Neumann or modified Harvard.

---

## Next Lesson

**Lesson 1.2 — Number Systems and Arithmetic**  
We examine how numbers are represented and manipulated inside a computer, beginning with the binary system that maps directly onto the two electrical states of digital circuits.

---

*End of Lesson 1.1*
