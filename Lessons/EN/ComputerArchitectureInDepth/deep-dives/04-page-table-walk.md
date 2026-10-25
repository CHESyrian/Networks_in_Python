# Deep Dive — Multi-Level Page-Table Walk with Numbers

**Companion to Lesson 4.3**  
**Estimated additional time:** 75–90 minutes  

---

## Goal

Walk a concrete 48-bit virtual address through a four-level page table (x86-64 style) and see exactly how the hardware obtains the final physical address or raises a page fault.

---

## 1. Address Format (x86-64, 4 KiB pages)

```
47                38 37          29 28          20 19          11 10          0
┌───────────────────┬──────────────┬──────────────┬──────────────┬────────────┐
│   Level 4 index   │ Level 3 idx  │ Level 2 idx  │ Level 1 idx  │   Offset   │
│     (9 bits)      │   (9 bits)   │   (9 bits)   │   (9 bits)   │  (12 bits) │
└───────────────────┴──────────────┴──────────────┴──────────────┴────────────┘
```

- 9 bits per level → 512 entries per page-table page  
- 12-bit offset → 4 KiB page  

---

## 2. Concrete Example

Virtual address (hex):

```
0x00007F3A_21C4_5000
```

Binary (lower 48 bits):

```
0000 0000 0000 0111 1111 0011 1010 0010 0001 1100 0100 0101 0000 0000 0000
```

Split:

| Field        | Bits (hex) | Decimal index |
|--------------|------------|---------------|
| Level 4      | 0x07F      | 127           |
| Level 3      | 0x0A8      | 168           |
| Level 2      | 0x10E      | 270           |
| Level 1      | 0x045      | 69            |
| Offset       | 0x000      | 0             |

---

## 3. The Walk (hardware or kernel page-table walker)

Assume the CR3 / page-table base register points to the root (Level 4) table in physical memory.

1. **Level 4**  
   Physical address of L4 table = CR3  
   Entry = L4[127]  
   → contains the physical address of the Level 3 table (plus flags).

2. **Level 3**  
   Entry = L3[168]  
   → physical address of the Level 2 table.

3. **Level 2**  
   Entry = L2[270]  
   → physical address of the Level 1 table (page-table page).

4. **Level 1**  
   Entry = L1[69]  
   → Physical Frame Number (PFN) + flags (Present, Writable, User, NX, …).

5. **Final physical address**  
   ```
   Physical Address = (PFN << 12) | Offset
   ```

If any entry has the Present bit clear, the walker raises a **page fault** and the OS must handle it.

---

## 4. Role of the TLB

The walk above costs several memory references. The TLB caches the final VPN → PFN translation (and often intermediate levels in modern designs).  

- TLB hit → physical address available in < 1 cycle.  
- TLB miss → full or partial walk, then TLB fill.

---

## 5. Huge Pages (brief)

A 2 MiB huge page uses only three levels; a 1 GiB page uses only two.  
Fewer levels → fewer memory references on a TLB miss and far higher TLB reach.

---

## 6. TLB Shootdown (multicore)

When one core changes a page-table entry that may be cached in other cores’ TLBs, it must interrupt those cores and force them to invalidate the stale entries. This is a TLB shootdown — an expensive but necessary coherence operation for the translation caches.

---

## Exercises

1. How many page-table levels are needed for a 39-bit virtual address with 4 KiB pages and 9-bit indices?  
2. Why is a 4-level walk especially costly without a TLB?  
3. A process has a 2 MiB huge-page mapping. How many levels does the walker traverse for an address inside that mapping (x86-64)?

**Answers**  
1. 39 − 12 = 27 bits of VPN; 27 / 9 = 3 levels.  
2. Each level is a dependent memory access; four serial DRAM accesses can cost hundreds of cycles.  
3. Three levels (the final “level 1” entry points directly to a 2 MiB frame).

---

*End of Deep Dive – Page-Table Walk*
