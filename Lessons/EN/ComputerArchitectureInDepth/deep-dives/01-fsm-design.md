# Deep Dive — Complete FSM Design Example

**Companion to Lesson 2.3**  
**Estimated additional time:** 90–120 minutes  

---

## Goal

Design a complete finite-state machine from specification to logic equations, using a simple traffic-light controller as the running example.

---

## 1. Specification

We want a Moore machine that cycles a traffic light:

- Green for 3 ticks  
- Yellow for 1 tick  
- Red for 2 ticks  
- then repeats  

A single input `timer` becomes true when the required number of ticks for the current colour has elapsed. (In a real system the timer would be another small counter FSM.)

![Traffic-light FSM](../diagrams/29-fsm-traffic.png)

---

## 2. State Diagram (already shown above)

| State | Meaning | Output (lights) | Next state when timer=1 |
|-------|---------|-----------------|-------------------------|
| S0    | Green   | Green on        | S1                      |
| S1    | Yellow  | Yellow on       | S2                      |
| S2    | Red     | Red on          | S0                      |

When timer=0 the machine stays in the current state.

---

## 3. State Encoding

Three states need at least two bits. We choose a simple binary encoding:

| State | Encoding (Q1 Q0) |
|-------|------------------|
| S0    | 00               |
| S1    | 01               |
| S2    | 10               |
| (unused) | 11            |

---

## 4. State Table

| Present Q1 Q0 | timer | Next Q1⁺ Q0⁺ | Outputs G Y R |
|---------------|-------|--------------|---------------|
| 0 0 (S0)      | 0     | 0 0          | 1 0 0         |
| 0 0 (S0)      | 1     | 0 1          | 1 0 0         |
| 0 1 (S1)      | 0     | 0 1          | 0 1 0         |
| 0 1 (S1)      | 1     | 1 0          | 0 1 0         |
| 1 0 (S2)      | 0     | 1 0          | 0 0 1         |
| 1 0 (S2)      | 1     | 0 0          | 0 0 1         |
| 1 1 (unused)  | X     | 0 0 (safe)   | 0 0 0         |

---

## 5. Next-State Logic

From the table we derive Boolean equations (you can use Karnaugh maps):

- \( Q1^+ = Q0 \cdot timer + Q1 \cdot \overline{timer} \)  
- \( Q0^+ = \overline{Q1} \cdot \overline{Q0} \cdot timer + \overline{Q1} \cdot Q0 \cdot \overline{timer} \)

(The exact simplified forms may vary slightly with don’t-care handling.)

---

## 6. Output Logic (Moore)

Because outputs depend only on the present state:

- \( G = \overline{Q1} \cdot \overline{Q0} \)  
- \( Y = \overline{Q1} \cdot Q0 \)  
- \( R = Q1 \cdot \overline{Q0} \)

---

## 7. Implementation Notes

- Realise the two state bits with D flip-flops.  
- The combinational logic above feeds the D inputs and the light outputs.  
- The same design process scales to far larger machines (protocol controllers, CPU control units, etc.).

---

## 8. Mealy vs Moore Trade-off (reminder)

- **Moore** – outputs are functions of state only → outputs change only on clock edges (glitch-free, registered).  
- **Mealy** – outputs can depend on inputs as well → potentially faster reaction, but outputs can glitch when inputs change.

---

## Exercises

1. Add a fourth state “Blinking Red” that is entered on a special input `emergency` and returns to S0 when emergency is released. Redraw the state diagram.  
2. Why did we assign the unused encoding 11 a safe next-state of 00?  
3. If we had chosen one-hot encoding (three flip-flops, one per state), what would the next-state equations look like for S0 → S1?

**Answers (brief)**  
1. New state S3; transition from any state on emergency=1; transition from S3 to S0 on emergency=0.  
2. So that a soft error or power-up into the illegal state still returns the machine to a known state.  
3. The flip-flop for S1 would be set when the S0 flip-flop is 1 and timer=1; the S0 flip-flop would be cleared under the same condition.

---

*End of Deep Dive – FSM Design*
