; Lesson 6 — Echo up to 64 bytes from stdin
; Build:
;   nasm -felf64 06_echo.asm -o 06_echo.o
;   ld 06_echo.o -o 06_echo
;   ./06_echo

global _start

section .bss
    buffer resb 64

section .text
_start:
    mov rax, 0                  ; sys_read
    mov rdi, 0                  ; stdin
    mov rsi, buffer
    mov rdx, 64
    syscall
    test rax, rax
    jle .exit

    mov rdx, rax                ; byte count
    mov rax, 1                  ; sys_write
    mov rdi, 1                  ; stdout
    mov rsi, buffer
    syscall

.exit:
    mov rax, 60
    xor rdi, rdi
    syscall
