; Lesson 1 — Hello, Assembly!
; Build:
;   nasm -felf64 01_hello.asm -o 01_hello.o
;   ld 01_hello.o -o 01_hello
;   ./01_hello

global _start

section .data
    message db "Hello, Assembly!", 10
    message_length equ $ - message

section .text
_start:
    mov rax, 1                  ; sys_write
    mov rdi, 1                  ; stdout
    mov rsi, message
    mov rdx, message_length
    syscall

    mov rax, 60                 ; sys_exit
    xor rdi, rdi
    syscall
