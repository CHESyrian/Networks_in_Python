# Computer Architecture & Digital Systems

## A Sequential Theoretical Curriculum — Beginner to Advanced

**Course type:** Self-paced modular learning path  
**Audience:** Learners with secondary-school mathematics who want a rigorous, bottom-up understanding of how computers work — from bits to operating systems  
**Estimated time:** 80–120 hours (depending on practice depth)  
**Format:** Markdown lessons ready for web, LMS, or PDF conversion  

---

## Pedagogical design principles

- **Scaffolded progression** — Each concept builds on the previous. No topic appears before its prerequisites.
- **Theory → Example → Practice** — Every lesson includes explanation, worked examples, key terms, and short formative exercises with answers.
- **Visual support** — Diagrams (PNG) live in `diagrams/` and `hardware/`; deep-dives live in `deep-dives/`.
- **Active learning** — Checkpoints after each module, exercises after major sections, and a cumulative final assessment.
- **Language** — Simple but precise. Technical terms are defined when introduced, then used consistently.

---

## Course structure at a glance

| Module | Title | Chapters | Est. hours |
|--------|-------|----------|------------|
| 1 | Foundations of Computing | 1–4 | 12–16 |
| 2 | Digital Logic and Circuit Design | 5–8 | 14–18 |
| 3 | Computer Organization and Processor Architecture | 9–13 | 18–24 |
| 4 | Memory Hierarchy and Storage | 14–17 | 12–16 |
| 5 | Low-Level Programming and Machine Code | 18–21 | 14–18 |
| 6 | Operating Systems and Hardware Interaction | 22–25 | 12–16 |
| 7 | Advanced Topics and System Integration | 26–28 | 8–12 |

**Total estimated time:** 80–120 hours (depending on practice depth).

---

## Detailed module → lesson mapping

### Module 1 — Foundations of Computing

- Lesson 1.1 – Introduction to Computer Systems (Ch. 1)
- Lesson 1.2 – Number Systems and Arithmetic (Ch. 2)
- Lesson 1.3 – Data Representation (Ch. 3)
- Lesson 1.4 – Boolean Algebra (Ch. 4)
- **Checkpoint 1**

### Module 2 — Digital Logic and Circuit Design

- Lesson 2.1 – Digital Logic Gates (Ch. 5)
- Lesson 2.2 – Combinational Logic Circuits (Ch. 6)
- Lesson 2.3 – Sequential Logic Circuits (Ch. 7)
- Lesson 2.4 – Digital Memory Fundamentals (Ch. 8)
- **Checkpoint 2**

### Module 3 — Computer Organization and Processor Architecture

- Lesson 3.1 – Computer Organization (Ch. 9)
- Lesson 3.2 – Instruction Set Architecture (Ch. 10)
- Lesson 3.3 – The Instruction Execution Cycle (Ch. 11)
- Lesson 3.4 – CPU Datapath and Control (Ch. 12)
- Lesson 3.5 – Advanced Processor Architecture (Ch. 13)
- **Checkpoint 3**

### Module 4 — Memory Hierarchy and Storage

- Lesson 4.1 – CPU Memory Hierarchy (Ch. 14)
- Lesson 4.2 – Cache Architecture (Ch. 15)
- Lesson 4.3 – Virtual Memory (Ch. 16)
- Lesson 4.4 – Secondary Storage and I/O (Ch. 17)
- **Checkpoint 4**

### Module 5 — Low-Level Programming and Machine Code

- Lesson 5.1 – Programming Language Translation (Ch. 18)
- Lesson 5.2 – Assembly Language Fundamentals (Ch. 19)
- Lesson 5.3 – C and the Machine-Level Model (Ch. 20)
- Lesson 5.4 – Debugging and Binary Analysis (Ch. 21)
- **Checkpoint 5**

### Module 6 — Operating Systems and Hardware Interaction

- Lesson 6.1 – Operating System Architecture (Ch. 22)
- Lesson 6.2 – Processes and Concurrency (Ch. 23)
- Lesson 6.3 – Boot Process and System Initialization (Ch. 24)
- Lesson 6.4 – Linux and Hardware Interfaces (Ch. 25)
- **Checkpoint 6**

### Module 7 — Advanced Topics and System Integration

- Lesson 7.1 – Performance and Parallel Computing (Ch. 26)
- Lesson 7.2 – Computer Architecture and Security (Ch. 27)
- Lesson 7.3 – Complete Computer System Integration (Ch. 28)
- **Final assessment**

---

## How to use this course

1. Work through the lessons in order.
2. Complete every formative exercise before moving on.
3. Use module checkpoints to consolidate knowledge.
4. Study the matching deep-dive after each main lesson that has one.
5. When diagrams appear, redraw them yourself — that strengthens understanding.
6. Further reading is listed in `deep-dives/` companions and in the final assessment document.

---

## Repository layout

```
00-COURSE-OVERVIEW.md
README.md
.gitignore
01-foundations/
02-digital-logic/
03-processor-architecture/
04-memory-hierarchy/
05-low-level-programming/
06-operating-systems/
07-advanced-topics/
deep-dives/
diagrams/
hardware/
```

---

## Deep-dive expansions

Companions live in `deep-dives/` and should be studied right after the matching main lesson.

| File | Topic | Expands |
|------|-------|---------|
| `01-fsm-design.md` | Complete FSM design example | Lesson 2.3 |
| `02-datapath-and-control-signals.md` | Concrete datapath + control tables | Lesson 3.4 |
| `03-cache-performance-amat.md` | AMAT & multilevel quantitative analysis | Lesson 4.2 |
| `04-page-table-walk.md` | 4-level page-table walk with numbers | Lesson 4.3 |
| `05-annotated-disassembly.md` | Annotated x86-64 disassembly | Lessons 5.2–5.3 |
| `06-out-of-order-renaming.md` | Register renaming & OoO example | Lesson 3.5 |
| `07-interrupts-and-exceptions.md` | Interrupt/exception entry & return | Lesson 6.1 |
| `08-speculative-side-channels.md` | Spectre-style side-channel walk-through | Lesson 7.2 |
| `09-ieee754-floating-point.md` | Rounding, denormals, NaNs, 0.1+0.2 | Lesson 1.3 |
| `10-performance-diagnosis-case-study.md` | End-to-end “why is this loop slow?” | Lesson 7.1 |
| `11-memory-consistency-and-fences.md` | Consistency models & fences | Lessons 4.2 / 7.1 |
| `12-pcie-and-modern-io.md` | PCIe, MSI/MSI-X, IOMMU | Lessons 4.4 / 6.4 |

---

## Build status

**Modules 1–7:** complete (core lessons + deep-dives + final assessment).

| Asset | Location | Count |
|-------|----------|-------|
| Core lessons | `01-foundations/` … `07-advanced-topics/` | 28 |
| Deep-dives | `deep-dives/` | 12 |
| Concept diagrams | `diagrams/` | 30 |
| Hardware illustrations | `hardware/` | 6 labeled PNGs + README |

*This curriculum prioritizes clarity, accuracy, and progressive mastery of computer architecture concepts.*
