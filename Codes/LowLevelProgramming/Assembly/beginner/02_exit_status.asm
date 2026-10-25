; Lesson 2 — Load constants, exit with status 42
; nasm -felf64 02_exit_status.asm -o 02_exit_status.o && ld 02_exit_status.o -o 02_exit_status
; ./02_exit_status ; echo $?

global _start

section .text
_start:
    mov rax, 42
    mov rdi, rax            ; exit status
    mov rax, 60             ; sys_exit
    syscall
