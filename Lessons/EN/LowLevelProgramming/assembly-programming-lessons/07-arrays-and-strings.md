# Lesson 7: Arrays and Strings

## Learning objectives

- Traverse byte and quadword arrays with pointer arithmetic
- Compute the length of a null-terminated string
- Process characters with byte registers (`al`, etc.)
- Copy a bounded number of bytes between buffers
- Treat user input as raw bytes until you explicitly add a terminator

## Arrays are contiguous memory

For an array of bytes, the next element is one address higher. For an array of quadwords, the next element is eight bytes higher.

```asm
; Count the length of a zero-terminated string.
; Input:  rdi = address of string
; Output: rax = length (excluding the null)
string_length:
    xor rax, rax
.next:
    cmp byte [rdi + rax], 0
    je  .done
    inc rax
    jmp .next
.done:
    ret
```

A buffer filled by `read` is **not** automatically null-terminated. Do not pass it to a routine that expects a C-style string unless you add a `0` yourself (and leave room for it).

## Byte registers for characters

```asm
    mov al, [rsi]
    cmp al, 'a'
    jb  .not_lower
    cmp al, 'z'
    ja  .not_lower
    sub al, 32              ; ASCII lower → upper
.not_lower:
    mov [rdi], al
```

This handles basic ASCII only, not Unicode or locale-aware case mapping.

## Copying bytes

```asm
; rsi = source, rdi = destination, rcx = count
.copy:
    test rcx, rcx
    jz   .finished
    mov  al, [rsi]
    mov  [rdi], al
    inc  rsi
    inc  rdi
    dec  rcx
    jmp  .copy
.finished:
```

Always respect the smaller of source length and destination capacity.

## Indexing quadword arrays

```asm
section .data
    values dq 10, 20, 30, 40, 50

; sum of five elements
    xor rax, rax
    xor rcx, rcx
.sum:
    cmp rcx, 5
    jge .done
    add rax, [values + rcx * 8]
    inc rcx
    jmp .sum
.done:
```

## Practice

1. Write `string_length` and test it on several literals.
2. Convert a null-terminated string to uppercase in place (ASCII).
3. Copy at most `n` bytes from one buffer to another; guarantee a trailing null if space remains.
4. Sum an array of ten `dq` constants defined in `.data`.
5. Count how many times the byte `'a'` appears in a buffer of known length.

## Review questions

1. Why is a `read` buffer not automatically a valid C string?
2. What does `[rdi + rax]` mean when `rax` is used as an index into a byte array?
3. How do you advance to the next element of a `dq` array?
4. Why process characters in `al` rather than the full `rax`?

## Key ideas

Arrays are just address arithmetic. Strings are arrays of bytes with a conventional terminator. Never assume a terminator exists unless you put it there.
