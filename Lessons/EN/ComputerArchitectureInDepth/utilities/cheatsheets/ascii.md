# ASCII Quick Reference

**Supports:** Lesson 1.3 – Data Representation, Module 5 (text handling in low-level code)

ASCII encodes 128 characters in 7 bits (commonly stored in 8-bit bytes with the high bit clear).

---

## 1. Control characters (0–31 and 127)

| Dec | Hex | Abbr | Meaning                  |
|-----|-----|------|--------------------------|
| 0   | 00  | NUL  | Null                     |
| 7   | 07  | BEL  | Bell                     |
| 8   | 08  | BS   | Backspace                |
| 9   | 09  | HT   | Horizontal Tab           |
| 10  | 0A  | LF   | Line Feed (Unix newline) |
| 11  | 0B  | VT   | Vertical Tab             |
| 12  | 0C  | FF   | Form Feed                |
| 13  | 0D  | CR   | Carriage Return          |
| 27  | 1B  | ESC  | Escape                   |
| 32  | 20  | SP   | Space                    |
| 127 | 7F  | DEL  | Delete                   |

Windows text files traditionally use CR+LF (`0D 0A`); Unix/Linux/macOS use LF (`0A`).

---

## 2. Printable characters (selected)

| Dec | Hex | Char | Dec | Hex | Char | Dec | Hex | Char |
|-----|-----|------|-----|-----|------|-----|-----|------|
| 33  | 21  | !    | 65  | 41  | A    | 97  | 61  | a    |
| 34  | 22  | "    | 66  | 42  | B    | 98  | 62  | b    |
| 35  | 23  | #    | 67  | 43  | C    | 99  | 63  | c    |
| 36  | 24  | $    | …   | …   | …    | …   | …   | …    |
| 47  | 2F  | /    | 90  | 5A  | Z    | 122 | 7A  | z    |
| 48  | 30  | 0    | 91  | 5B  | [    | 123 | 7B  | {    |
| 49  | 31  | 1    | 92  | 5C  | \    | 124 | 7C  | \|   |
| …   | …   | …    | 93  | 5D  | ]    | 125 | 7D  | }    |
| 57  | 39  | 9    | 94  | 5E  | ^    | 126 | 7E  | ~    |
| 58  | 3A  | :    | 95  | 5F  | _    |     |     |      |
| 64  | 40  | @    | 96  | 60  | `    |     |     |      |

---

## 3. Useful ranges

| Range (hex) | Content              |
|-------------|----------------------|
| 30–39       | Digits `'0'`–`'9'`   |
| 41–5A       | Upper-case letters   |
| 61–7A       | Lower-case letters   |
| 20          | Space                |
| 09          | Tab                  |
| 0A          | Newline (LF)         |

Case conversion:

\[
\text{lower} = \text{upper} + 0x20 \qquad (A \leftrightarrow a)
\]

---

## 4. Beyond ASCII

Modern systems use Unicode; UTF-8 is the dominant encoding. The first 128 Unicode code points are identical to ASCII, so plain ASCII text is valid UTF-8.

---

## 5. Quick practice

1. What is the ASCII code (hex) of the character `'A'`?
2. What character has code `0x0A`?
3. How do you convert an upper-case letter to lower-case using only arithmetic?
4. Why is ASCII text also valid UTF-8?

<details>
<summary>Answers</summary>

1. `0x41`
2. Line Feed (newline on Unix)
3. Add `0x20` (or 32 decimal)
4. Because the first 128 Unicode code points coincide with ASCII and UTF-8 encodes them as single bytes with the high bit clear.

</details>
