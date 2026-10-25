; Lesson 5 — Sum 1..10 in a loop, exit with sum (55)
; nasm -felf64 05_sum.asm -o 05_sum.o && ld 05_sum.o -o 05_sum
; ./05_sum ; echo $?

global _start

section .text
_start:
    xor rax, rax            ; sum
    mov rcx, 10
.loop:
    add rax, rcx
    dec rcx
    jnz .loop

    mov rdi, rax            ; exit status = 55
    mov rax, 60
    syscall
