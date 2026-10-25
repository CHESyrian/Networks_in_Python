; Lesson 7 — Compute length of a zero-terminated message, write it as a digit count via exit
; Actually: print the message and exit 0 (length used for write)
; nasm -felf64 07_strlen.asm -o 07_strlen.o && ld 07_strlen.o -o 07_strlen

global _start

section .data
    msg db "Assembly strings", 10, 0

section .text
_start:
    ; strlen in rax
    lea rdi, [msg]
    xor rax, rax
.len:
    cmp byte [rdi + rax], 0
    je  .print
    inc rax
    jmp .len

.print:
    mov rdx, rax            ; count (includes newline if present before 0)
    mov rax, 1              ; write
    mov rdi, 1
    lea rsi, [msg]
    syscall

    mov rax, 60
    xor rdi, rdi
    syscall
