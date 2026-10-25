# Latch & Flip-Flop Behaviour Reference

**Supports:** Lesson 2.3 – Sequential Logic Circuits, Deep Dive 01 (FSM Design)

---

## 1. Terminology

| Term        | Sensitivity     | Typical use                          |
|-------------|-----------------|--------------------------------------|
| Latch       | Level-sensitive | Transparent while enable is active   |
| Flip-flop   | Edge-triggered  | Samples input only on a clock edge   |

Modern synchronous digital design uses **edge-triggered flip-flops** almost exclusively.

---

## 2. SR Latch (NOR implementation)

| S | R | Q (next) | Action                     |
|---|---|----------|----------------------------|
| 0 | 0 | Q        | Hold previous state        |
| 0 | 1 | 0        | Reset                      |
| 1 | 0 | 1        | Set                        |
| 1 | 1 | —        | Invalid (both outputs low) |

The combination S = R = 1 is forbidden for the basic NOR SR latch.

---

## 3. D Latch (transparent latch)

| Enable | D | Q (next)     |
|--------|---|--------------|
| 0      | × | Q (hold)     |
| 1      | 0 | 0            |
| 1      | 1 | 1            |

While enable is high the output follows D; on the falling edge of enable the last value is stored.

---

## 4. D Flip-Flop (edge-triggered)

| Clock edge | D | Q (next) |
|------------|---|----------|
| rising ↑   | 0 | 0        |
| rising ↑   | 1 | 1        |
| no edge    | × | Q (hold) |

Only the value of D present at the active edge is captured. Between edges the output is stable.

Negative-edge-triggered flip-flops sample on the falling edge instead.

---

## 5. JK Flip-Flop

| J | K | Q (next) | Behaviour |
|---|---|----------|-----------|
| 0 | 0 | Q        | Hold      |
| 0 | 1 | 0        | Reset     |
| 1 | 0 | 1        | Set       |
| 1 | 1 | ¬Q       | Toggle    |

Historically important; less common in modern standard-cell libraries than D flip-flops.

---

## 6. T Flip-Flop (toggle)

| T | Q (next) |
|---|----------|
| 0 | Q        |
| 1 | ¬Q       |

Can be built from a JK with J = K = T, or from a D flip-flop with \(D = T \oplus Q\).

---

## 7. Essential timing parameters

| Parameter                    | Symbol     | Meaning |
|------------------------------|------------|---------|
| Setup time                   | \(t_{su}\) | How long D must be stable *before* the active clock edge |
| Hold time                    | \(t_h\)    | How long D must remain stable *after* the active clock edge |
| Clock-to-Q delay             | \(t_{CQ}\) | Delay from clock edge until Q becomes valid |
| Minimum clock period         | \(T_{clk}\) | Must satisfy \(t_{CQ} + t_{\text{logic}} + t_{su} \le T_{clk}\) |

Violating setup or hold times can produce **metastability** or an incorrect captured value.

---

## 8. Textual symbol (positive-edge D FF)

```
      D ──►|    |
           | FF |──► Q
    clk ──►|>   |
           |    |──► Q̅
```

The triangle on the clock input indicates edge triggering; a bubble on the clock input would indicate negative-edge triggering.

---

## 9. Quick practice

1. What is the essential difference between a D latch and a D flip-flop?
2. Why is the SR latch input combination S = R = 1 forbidden?
3. A D flip-flop has \(t_{su} = 0.5\) ns, \(t_{CQ} = 1.2\) ns and the combinational logic between flip-flops needs 3 ns. What is the minimum clock period?
4. How can you turn a D flip-flop into a T flip-flop?

<details>
<summary>Answers</summary>

1. A latch is level-sensitive (transparent while enable is high); a flip-flop is edge-triggered (samples only on the clock edge).
2. Both outputs are forced low, destroying the complementary relationship and creating a race when the inputs return to 0.
3. \(T_{clk} \ge 1.2 + 3 + 0.5 = 4.7\) ns.
4. Connect \(D = T \oplus Q\) (feedback from the output through an XOR with the T input).

</details>
