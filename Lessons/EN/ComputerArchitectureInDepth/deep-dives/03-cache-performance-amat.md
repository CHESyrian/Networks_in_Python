# Deep Dive — Cache Performance & AMAT

**Companion to Lesson 4.2**  
**Estimated additional time:** 75–90 minutes  

---

## Goal

Move from qualitative cache knowledge to quantitative performance analysis using the Average Memory Access Time (AMAT) formula and multilevel hierarchies.

---

## 1. The AMAT Formula

![AMAT concept](../diagrams/30-amat.png)

For a single-level cache:

\[
\text{AMAT} = \text{Hit Time} + \text{Miss Rate} \times \text{Miss Penalty}
\]

- **Hit Time** – cycles (or ns) to satisfy a reference that hits.  
- **Miss Rate** – fraction of references that miss (0 … 1).  
- **Miss Penalty** – extra cycles needed to fetch the block from the next level and restart the access.

---

## 2. Worked Example – L1 only

- L1 Hit Time = 1 cycle  
- L1 Miss Rate = 5 % = 0.05  
- Miss Penalty (to main memory) = 100 cycles  

\[
\text{AMAT} = 1 + 0.05 \times 100 = 6 \text{ cycles}
\]

Even a modest miss rate multiplies the effective cost of every memory reference.

---

## 3. Multilevel AMAT (recursive)

When an L2 cache is present, the miss penalty of L1 becomes the AMAT of L2:

\[
\text{AMAT}_{L1} = \text{HitTime}_{L1} + \text{MissRate}_{L1} \times \text{AMAT}_{L2}
\]

\[
\text{AMAT}_{L2} = \text{HitTime}_{L2} + \text{MissRate}_{L2} \times \text{MissPenalty}_{Mem}
\]

**Example numbers**

| Level | Hit Time | Local Miss Rate | Miss Penalty |
|-------|----------|-----------------|--------------|
| L1    | 1        | 5 %             | (L2 AMAT)    |
| L2    | 10       | 20 %            | 100          |
| Mem   | –        | –               | –            |

First compute L2:

\[
\text{AMAT}_{L2} = 10 + 0.20 \times 100 = 30 \text{ cycles}
\]

Then L1:

\[
\text{AMAT}_{L1} = 1 + 0.05 \times 30 = 2.5 \text{ cycles}
\]

Adding a second-level cache reduced AMAT from 6 cycles to 2.5 cycles.

---

## 4. Global vs Local Miss Rate

- **Local miss rate** – misses at that level divided by references that reached that level.  
- **Global miss rate** – misses at that level divided by *all* processor references.

Global miss rate of L2 = MissRate_L1 × MissRate_L2  
(in the example: 0.05 × 0.20 = 0.01 = 1 %)

---

## 5. Effect of Block Size and Associativity (qualitative + numbers)

| Change                    | Compulsory | Capacity | Conflict | Typical impact on miss rate |
|---------------------------|------------|----------|----------|-----------------------------|
| Larger block              | ↓          | ↑ or ↓   | –        | Helps spatial locality; can hurt if too large |
| Higher associativity      | –          | –        | ↓        | Reduces conflict misses     |
| Larger total cache size   | –          | ↓        | ↓        | Reduces capacity & conflict |

Rule of thumb (very approximate): doubling cache size reduces miss rate by roughly √2 for many workloads, but returns diminish.

---

## 6. AMAT and Overall Performance

Recall:

\[
\text{CPU Time} \propto \text{Instruction Count} \times \text{CPI} \times \text{Clock Cycle}
\]

Memory stall cycles are part of CPI:

\[
\text{Memory-stall cycles per instruction} = \text{Memory accesses per instruction} \times \text{Miss Rate} \times \text{Miss Penalty}
\]

A high AMAT therefore directly inflates CPI.

---

## Exercises

1. L1: HitTime=2, MissRate=3 %, MissPenalty=80. Compute AMAT.  
2. Add an L2 with HitTime=12, local MissRate=25 %, memory penalty=80. What is the new AMAT seen by the processor?  
3. Why can a larger block size sometimes *increase* the miss rate?

**Answers**  
1. 2 + 0.03×80 = 4.4 cycles.  
2. AMAT_L2 = 12 + 0.25×80 = 32; AMAT_L1 = 2 + 0.03×32 = 2.96 cycles.  
3. Larger blocks reduce the number of blocks in the cache, increasing capacity and conflict misses; they also waste bandwidth when spatial locality is weak.

---

*End of Deep Dive – Cache Performance & AMAT*
