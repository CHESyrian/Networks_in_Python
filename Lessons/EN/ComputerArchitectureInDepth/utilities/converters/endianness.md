# Endianness Quick Reference

**Supports:** Lesson 1.3 – Data Representation, Lesson 5.4 – Debugging and Binary Analysis

---

## 1. Definition

**Endianness** is the order in which the bytes of a multi-byte value are stored in memory.

- **Big-endian** — most-significant byte at the lowest address (“big end” first).
- **Little-endian** — least-significant byte at the lowest address (“little end” first).

---

## 2. Concrete example: 32-bit value `0x12345678`

| Address | Big-endian | Little-endian |
|---------|------------|---------------|
| base+0  | `12`       | `78`          |
| base+1  | `34`       | `56`          |
| base+2  | `56`       | `34`          |
| base+3  | `78`       | `12`          |

---

## 3. Common platforms

| Architecture / environment      | Dominant endianness |
|---------------------------------|---------------------|
| x86 / x86-64                    | Little-endian       |
| ARM (most modern configurations)| Little-endian       |
| RISC-V (most configurations)    | Little-endian       |
| PowerPC (classic)               | Big-endian          |
| Network byte order (TCP/IP)     | Big-endian          |
| Java Virtual Machine            | Big-endian          |
| Many network protocols & files  | Big-endian          |

Modern ISAs are often **bi-endian** (can operate in either mode), but the software ecosystem usually settles on one convention.

---

## 4. Why it matters

1. **Binary files & network protocols** — multi-byte integers must be written and read with a defined order.
2. **Debugging** — memory dumps and register windows must be interpreted with the correct byte order.
3. **Type punning / unions** — reinterpreting the same bytes as different widths yields different numeric values under different endianness.
4. **Serialization libraries** — must document or fix the endianness they use.

---

## 5. Detecting host endianness

### C
```c
#include <stdint.h>
#include <stdio.h>

int main(void) {
    uint32_t x = 0x01020304;
    unsigned char *p = (unsigned char *)&x;
    if (p[0] == 0x01)
        puts("big-endian");
    else if (p[0] == 0x04)
        puts("little-endian");
    return 0;
}
```

### Python
```python
import sys
print(sys.byteorder)   # 'little' or 'big'
```

---

## 6. Network byte-order helpers (POSIX)

| Function | Direction                  |
|----------|----------------------------|
| `htons`  | host → network (16-bit)    |
| `htonl`  | host → network (32-bit)    |
| `ntohs`  | network → host (16-bit)    |
| `ntohl`  | network → host (32-bit)    |

These are no-ops on big-endian hosts and perform a byte-swap on little-endian hosts.

---

## 7. Quick practice

1. The 32-bit value `0xAABBCCDD` is stored at address `0x1000` on a little-endian machine. What byte is at address `0x1002`?
2. A big-endian system writes the 16-bit value `0x1234` to a file. A little-endian system reads the two bytes in order as a 16-bit integer. What value does it obtain?
3. Why do network protocols almost always use big-endian?

<details>
<summary>Answers</summary>

1. `BB` (bytes in memory: DD, CC, BB, AA)
2. `0x3412`
3. Historical convention (originating with early Internet protocols) that provides a single, unambiguous on-the-wire order independent of host architecture.

</details>
