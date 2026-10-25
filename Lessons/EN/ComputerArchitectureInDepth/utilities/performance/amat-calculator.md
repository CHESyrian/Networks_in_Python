# AMAT — Average Memory Access Time

**Supports:** Lesson 4.2 – Cache Architecture, Deep Dive 03 (Cache Performance & AMAT)

---

## 1. Core formula

\[
\text{AMAT} = \text{Hit time} + \text{Miss rate} \times \text{Miss penalty}
\]

Times are normally expressed in CPU clock cycles (or in a common unit such as nanoseconds).

---

## 2. Multi-level caches

For a hierarchy L1 → L2 → Main memory:

\[
\begin{align*}
\text{AMAT} &= \text{HitTime}_{L1} \\
&\quad + \text{MissRate}_{L1} \times \bigl(
    \text{HitTime}_{L2}
  + \text{MissRate}_{L2} \times \text{MissPenalty}_{L2\to Mem}
\bigr)
\end{align*}
\]

Miss rates are **local** (misses observed at that level divided by the accesses that reached that level) unless a problem explicitly gives global miss rates.

---

## 3. Worked example

Given:

- L1 hit time = 1 cycle  
- L1 miss rate = 5 %  
- L2 hit time = 10 cycles  
- L2 local miss rate = 20 %  
- Memory access = 100 cycles  

\[
\begin{align*}
\text{AMAT} &= 1 + 0.05 \times (10 + 0.20 \times 100) \\
&= 1 + 0.05 \times 30 \\
&= 1 + 1.5 = 2.5 \text{ cycles}
\end{align*}
\]

---

## 4. Relationship to CPI

If each instruction performs on average \(m\) memory references (instruction fetches + data accesses):

\[
\text{CPI}_{\text{memory contribution}} \approx m \times \text{AMAT}
\]

Exact accounting depends on separate instruction/data caches and on the pipeline model.

---

## 5. Common pitfalls

1. Mixing local and global miss rates inside the same formula.
2. Forgetting that a multi-level expansion already includes the lower-level hit time inside the miss penalty.
3. Using percentages (5) instead of fractions (0.05).
4. Ignoring write-policy effects (write-back vs write-through, write buffers) when the question involves stores.

---

## 6. Quick mental checks

| Situation                     | Expected effect on AMAT          |
|-------------------------------|----------------------------------|
| Halve the miss rate           | Roughly halves the miss term     |
| Double the miss penalty       | Doubles the miss term            |
| Improve hit time by 1 cycle   | Subtracts 1 from AMAT            |
| Insert a faster L2            | Reduces the effective L1 miss penalty |

A cache helps only when the reduction in miss penalty outweighs any increase in hit time.

---

## 7. Quick practice

1. L1 hit = 2 cycles, miss rate = 4 %, memory = 80 cycles. Compute AMAT (no L2).
2. Same L1, plus L2 hit = 12 cycles and L2 miss rate = 25 %. Memory still 80 cycles. New AMAT?
3. Why must miss rates be expressed as fractions (0.04) rather than percentages (4) in the formula?

<details>
<summary>Answers</summary>

1. \(2 + 0.04 \times 80 = 2 + 3.2 = 5.2\) cycles  
2. \(2 + 0.04 \times (12 + 0.25 \times 80) = 2 + 0.04 \times 32 = 2 + 1.28 = 3.28\) cycles  
3. Because the formula multiplies the miss rate by a time; using 4 would inflate the result by a factor of 100.

</details>
