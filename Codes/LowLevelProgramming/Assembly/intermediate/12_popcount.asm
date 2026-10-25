; Lesson 12 — popcount64(rdi) -> rax
; Build with C driver:
;   nasm -felf64 12_popcount.asm -o 12_popcount.o
;   gcc 12_popcount_main.c 12_popcount.o -o 12_popcount_app

default rel
global popcount64

section .text
popcount64:
    xor  eax, eax
    test rdi, rdi
    jz   .done
.loop:
    inc  eax
    mov  rcx, rdi
    dec  rcx
    and  rdi, rcx
    jnz  .loop
.done:
    ret
