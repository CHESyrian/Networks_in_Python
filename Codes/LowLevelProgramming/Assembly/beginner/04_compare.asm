; Lesson 4 — Compare two values, exit with 0 (eq), 1 (first>), 2 (first<)
; nasm -felf64 04_compare.asm -o 04_compare.o && ld 04_compare.o -o 04_compare

global _start

section .text
_start:
    mov rax, 15
    mov rbx, 20
    cmp rax, rbx
    jg  .greater
    jl  .less
    xor rdi, rdi          ; equal → exit 0
    jmp .exit
.greater:
    mov rdi, 1
    jmp .exit
.less:
    mov rdi, 2
.exit:
    mov rax, 60
    syscall
