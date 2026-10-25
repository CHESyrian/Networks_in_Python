# Lesson 2.4 — Digital Memory Fundamentals

**Module:** 2 – Digital Logic and Circuit Design  
**Chapter:** 8  
**Estimated Time:** 150–180 minutes  
**Level:** Intermediate  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Explain the basic concept of digital storage and the need for random-access memory.
2. Contrast the operating principles of SRAM and DRAM.
3. Describe ROM and the main families of programmable non-volatile memory.
4. Understand how a memory array is organised with address lines, data lines, and control signals.
5. Analyse a simple read and write cycle.
6. Calculate capacity and organisation of a memory chip from its pin description.
7. Sketch how a larger memory can be built from smaller arrays using decoders and registers.

---

## Prerequisites

- Lessons 2.1–2.3 (gates, combinational circuits, sequential elements)
- Understanding of binary addressing

---

## 1. The Concept of Digital Storage

A memory must be able to:

- Accept a binary address that selects one storage location
- Accept or deliver a binary data word
- Retain the stored information for a useful length of time (volatile or non-volatile)

The ideal characteristics are: large capacity, short access time, low energy, low cost per bit, and non-volatility. No single technology optimises all of these simultaneously; this is why computer systems contain a **memory hierarchy** (explored in Module 4).

---

## 2. SRAM and DRAM Principles

### Static RAM (SRAM)

- Each bit is stored in a bistable circuit (typically six transistors forming two cross-coupled inverters plus access transistors).
- The information is retained as long as power is supplied — no refresh is required.
- Fast, relatively high power, high cost per bit.
- Used for CPU caches and small on-chip memories.

### Dynamic RAM (DRAM)

- Each bit is stored as charge on a tiny capacitor, accessed through a single transistor.
- The charge leaks away, so every bit must be **refreshed** periodically (typically every 32–64 ms).
- Far higher density and lower cost per bit than SRAM.
- Used for main system memory (the modules you install in a PC).

| Characteristic     | SRAM              | DRAM                  |
|--------------------|-------------------|-----------------------|
| Storage element    | Flip-flop (6T)    | Capacitor + 1T        |
| Refresh needed     | No                | Yes                   |
| Speed              | Faster            | Slower                |
| Density / cost     | Lower / higher    | Higher / lower        |
| Typical use        | Caches            | Main memory           |

---

## 3. ROM and Programmable Memory

**Read-Only Memory (ROM)** traditionally holds data that is written once (at manufacture) and thereafter only read. Modern non-volatile technologies blur the distinction:

- **Mask ROM** — data fixed at fabrication time  
- **PROM** — programmable once by the user (fuses)  
- **EPROM** — erasable by ultraviolet light  
- **EEPROM / Flash** — electrically erasable; flash is the dominant technology for SSDs, USB drives, and embedded code storage

Flash memory itself appears in two organisations: NOR (random-access friendly) and NAND (high density, page-oriented).

---

## 4. Memory Cells and Memory Arrays

Individual storage cells are arranged in a two-dimensional **array**.  

- Horizontal lines are usually **word lines** (selected by the row decoder).  
- Vertical lines are **bit lines** (connected to sense amplifiers and the data path).

A single address is split into a row part and a column part. The row decoder activates one word line; the column decoder (or multiplexers) selects which bit lines are connected to the external data pins.

---

## 5. Address Lines and Data Lines

A memory chip with \( k \) address pins can select \( 2^k \) distinct locations.  
If each location holds \( n \) bits, the chip is said to be organised as \( 2^k \times n \).

Example: a 1 Mib × 8 chip has 20 address pins (because \( 2^{20} = 1\,048\,576 \)) and 8 data pins.

Additional control pins are almost always present:

- **CS / CE** — Chip Select / Chip Enable  
- **WE** — Write Enable  
- **OE** — Output Enable  
- For DRAM: **RAS**, **CAS**, and a clock for synchronous DRAM (SDRAM / DDR)

---

## 6. Read and Write Operations

**Typical asynchronous SRAM read cycle**

1. Apply address.  
2. Assert Chip Select and Output Enable.  
3. After the access time \( t_{AA} \), valid data appears on the data pins.  
4. De-assert control signals.

**Write cycle**

1. Apply address and data.  
2. Assert Chip Select and Write Enable (with appropriate timing).  
3. Data is latched into the selected cells.  
4. De-assert controls.

DRAM cycles are more complex because of the multiplexed address (row then column) and the need for periodic refresh.

---

## 7. Memory Capacity and Organisation

Capacity is conventionally expressed in bits or bytes using binary prefixes:

- 1 Kib = \( 2^{10} \) bits  
- 1 Mib = \( 2^{20} \) bits  
- 1 Gib = \( 2^{30} \) bits  

(Note the distinction between kibibit/Mebibit and the decimal kilobit/Megabit sometimes used in marketing.)

Organisation is written \( \text{depth} \times \text{width} \).  
A 64 Mib × 16 DRAM contains \( 64 \times 2^{20} \times 16 \) bits = 1 Gibit total.

---

## 8. Building Larger Memories from Smaller Ones

Suppose we need a 4 KiB memory but only possess 1 KiB × 8 chips.

- Use four chips for the data width or for the address depth.  
- A 2-to-4 decoder driven by the two most-significant address bits can select which chip is active.  
- The lower address bits go in parallel to every chip.  
- Data buses are tied together (with careful enable control).

Registers can be used as tiny, ultra-fast memories (e.g., the register file of a CPU is essentially a multi-ported SRAM built from flip-flops).

---

## Key Terms

| Term            | Definition |
|-----------------|------------|
| SRAM            | Static RAM — bistable cell, no refresh |
| DRAM            | Dynamic RAM — capacitor storage, needs refresh |
| ROM / Flash     | Non-volatile memory technologies |
| Word line       | Horizontal select line in a memory array |
| Bit line        | Vertical data line in a memory array |
| Access time     | Delay from address valid to data valid |
| Organisation    | Depth × width of a memory chip |

---

## Formative Exercises

### Exercise 1
A memory chip has 16 address pins and 8 data pins. What is its capacity in bytes? What is its organisation?

**Answer**  
\( 2^{16} = 65\,536 \) locations × 8 bits = 64 KiB. Organisation: 64 Kib × 8 (or 64 Ki × 8).

### Exercise 2
Why must DRAM be refreshed while SRAM need not be?

**Answer**  
DRAM stores charge on a capacitor that leaks; the charge must be restored periodically. SRAM stores state in a cross-coupled inverter loop that remains stable as long as power is present.

### Exercise 3
Sketch (or describe) how two 8 Kib × 8 SRAM chips can be combined to form a 16 Kib × 8 memory.

**Answer**  
Connect address bits A0–A12 to both chips. Use A13 to drive the Chip-Select of the first chip and its complement to drive the Chip-Select of the second chip. Tie the data buses together.

### Exercise 4 (deeper)
A certain DRAM has a 4 096-cycle refresh requirement every 64 ms. If the memory is organised as 4 096 rows, how often must each row be refreshed, and what is the maximum time the memory can be unavailable for normal accesses during a full refresh burst?

**Answer**  
Each row must be refreshed every 64 ms. A full burst of 4 096 refreshes occupies a time determined by the row-cycle time; that interval is the longest continuous period the DRAM is busy with refresh (modern controllers interleave refreshes so the impact is smaller).

### Exercise 5 (deeper)
Explain why the register file of a high-performance CPU is almost always implemented with multi-ported SRAM rather than a simple single-ported SRAM or a bank of ordinary flip-flops.

**Answer**  
A modern pipeline needs to read two (or more) source registers and write one destination register in the same cycle. Multi-ported SRAM provides the necessary simultaneous access ports; ordinary flip-flops would require a large multiplexer tree and would be slower and larger for a wide register file.

---

## Summary

- Digital memory provides addressable storage of binary information.
- SRAM is fast and static; DRAM is dense and requires refresh.
- Non-volatile technologies (especially flash) hold firmware and bulk storage.
- Memory chips are organised as arrays addressed by row and column; capacity and organisation are calculated from the number of address and data pins.
- Larger logical memories are built by combining smaller physical chips with decoding logic.

---

## Checkpoint 2 — Digital Logic and Circuit Design

Before proceeding to processor architecture, confirm that you can:

1. Draw and analyse the basic gates and a simple combinational circuit (adder, MUX, decoder).  
2. Explain the difference between a latch and a flip-flop and the meaning of setup/hold time.  
3. Describe how a small finite-state machine is designed.  
4. Contrast SRAM and DRAM and calculate the capacity of a memory chip from its pin count.

---

## Next Module

**Module 3 — Computer Organization and Processor Architecture**  
We assemble the combinational and sequential blocks into a working processor: registers, ALU, control unit, instruction formats, and the fetch–decode–execute cycle.

---

*End of Lesson 2.4*
