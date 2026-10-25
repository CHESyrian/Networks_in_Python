default rel
global count_ascii_words

section .text
; size_t count_ascii_words(const unsigned char *buffer, size_t length)
; rdi = buffer, rsi = length, rax = word count
; Caller-saved registers rax, rcx, rdx, r8, and r9 may be clobbered.
count_ascii_words:
    xor eax, eax            ; word count
    xor ecx, ecx            ; index
    xor r8d, r8d            ; in_word flag

.scan:
    cmp rcx, rsi
    jae .done
    mov dl, [rdi + rcx]

    cmp dl, 'A'
    jb .separator
    cmp dl, 'Z'
    jbe .letter
    cmp dl, 'a'
    jb .separator
    cmp dl, 'z'
    ja .separator

.letter:
    test r8d, r8d
    jnz .next
    inc rax
    mov r8d, 1
    jmp .next

.separator:
    xor r8d, r8d

.next:
    inc rcx
    jmp .scan

.done:
    ret

section .note.GNU-stack noalloc noexec nowrite progbits
