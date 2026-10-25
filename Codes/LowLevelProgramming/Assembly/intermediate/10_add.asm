; Lesson 10 — C-callable add_numbers
; nasm -felf64 10_add.asm -o 10_add.o
; gcc 10_main.c 10_add.o -o 10_add_app

default rel
global add_numbers

section .text
add_numbers:
    lea rax, [rdi + rsi]
    ret
