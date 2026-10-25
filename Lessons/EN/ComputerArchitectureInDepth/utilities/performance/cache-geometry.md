# Cache Geometry Calculator

**Supports:** Lesson 4.2 – Cache Architecture, Deep Dive 03

Given cache size, block size and associativity, a memory address is split into **tag**, **index** and **offset** fields.

---

## 1. Parameters and relationships

| Symbol | Meaning                     |
|--------|-----------------------------|
| \(C\)  | Cache size (bytes)          |
| \(B\)  | Block (line) size (bytes)   |
| \(A\)  | Associativity (ways)        |
| \(N\)  | Number of sets              |
| \(m\)  | Address width (bits)        |

\[
N = \frac{C}{B \times A}
\]

\[
\text{offset bits} = \log_2 B
\]

\[
\text{index bits}  = \log_2 N
\]

\[
\text{tag bits}    = m - \text{index bits} - \text{offset bits}
\]

---

## 2. Worked examples

### Direct-mapped
- \(C = 32\) KiB = 32 768 B  
- \(B = 64\) B  
- \(A = 1\)  
- \(m = 32\) bits  

\[
N = \frac{32768}{64 \times 1} = 512 \text{ sets}
\]

- offset = \(\log_2 64 = 6\) bits  
- index  = \(\log_2 512 = 9\) bits  
- tag    = \(32 - 9 - 6 = 17\) bits  

### 4-way set-associative (same size & block)
\[
N = \frac{32768}{64 \times 4} = 128 \text{ sets}
\]

- offset = 6 bits  
- index  = \(\log_2 128 = 7\) bits  
- tag    = \(32 - 7 - 6 = 19\) bits  

Higher associativity shrinks the index field and enlarges the tag.

---

## 3. Address bit layout (32-bit address)

```
Direct-mapped:
┌──────────────────┬─────────┬────────┐
│     tag (17)     │ index(9)│offset(6)│
└──────────────────┴─────────┴────────┘

4-way set-associative:
┌────────────────────┬───────┬────────┐
│      tag (19)      │index(7)│offset(6)│
└────────────────────┴───────┴────────┘
```

---

## 4. Useful capacity identities

| Quantity               | Formula                              |
|------------------------|--------------------------------------|
| Number of blocks       | \(C / B\)                            |
| Number of sets         | \(C / (B \times A)\)                 |
| Blocks per set         | \(A\)                                |
| Total tag-bit storage* | \((C / B) \times\) (tag bits)        |

\*Ignoring valid, dirty and replacement-policy bits.

---

## 5. Powers of two (quick reference)

| Bits | Value    | Bits | Value     |
|------|----------|------|-----------|
| 6    | 64       | 12   | 4 096     |
| 7    | 128      | 13   | 8 192     |
| 8    | 256      | 14   | 16 384    |
| 9    | 512      | 15   | 32 768    |
| 10   | 1 024    | 16   | 65 536    |
| 11   | 2 048    | 20   | 1 048 576 |

Cache sizes are almost always powers of two so that index and offset fields fall on clean bit boundaries.

---

## 6. Quick practice

1. 16 KiB direct-mapped cache, 32-byte blocks, 32-bit addresses. How many index bits?
2. Same cache but 8-way set-associative. How many tag bits?
3. Why does increasing associativity increase the number of tag bits?

<details>
<summary>Answers</summary>

1. \(N = 16384 / 32 = 512\) → \(\log_2 512 = 9\) index bits.  
2. \(N = 16384 / (32 \times 8) = 64\) → index = 6 bits → tag = \(32 - 6 - 5 = 21\) bits.  
3. Fewer sets are needed, so the index field shrinks; the saved bits move into the tag.

</details>
