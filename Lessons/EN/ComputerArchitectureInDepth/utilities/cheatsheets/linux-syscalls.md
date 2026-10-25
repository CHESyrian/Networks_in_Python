# Linux System-Call Quick Reference (x86-64 & RISC-V)

**Supports:** Lesson 6.4 – Linux and Hardware Interfaces, Lesson 5.4

System calls are the controlled interface from user space into the kernel. Numbers differ by architecture.

---

## 1. x86-64 Linux

Calling convention for syscalls (differs slightly from ordinary function calls):

| Role           | Register |
|----------------|----------|
| syscall number | rax      |
| arg 1          | rdi      |
| arg 2          | rsi      |
| arg 3          | rdx      |
| arg 4          | r10      |
| arg 5          | r8       |
| arg 6          | r9       |
| return value   | rax      |

Instruction: `syscall`

### Selected numbers (x86-64)

| Number | Name          | Purpose                        |
|--------|---------------|--------------------------------|
| 0      | read          | read from file descriptor      |
| 1      | write         | write to file descriptor       |
| 2      | open          | open file                      |
| 3      | close         | close file descriptor          |
| 9      | mmap          | map memory                     |
| 11     | munmap        | unmap memory                   |
| 39     | getpid        | process ID                     |
| 57     | fork          | create process (legacy)        |
| 59     | execve        | execute program                |
| 60     | exit          | terminate process              |
| 61     | wait4         | wait for process               |
| 63     | uname         | system information             |
| 228    | clock_gettime | high-resolution time           |

Full list: kernel header `unistd_64.h` or `man 2 syscalls`.

---

## 2. RISC-V Linux (RV64)

| Role           | Register |
|----------------|----------|
| syscall number | a7       |
| arg 1–6        | a0–a5    |
| return value   | a0       |

Instruction: `ecall`

Common educational subset (confirm exact numbers against your kernel headers):

| Name     | Typical arguments              |
|----------|--------------------------------|
| read     | fd, buf, count                 |
| write    | fd, buf, count                 |
| openat   | dirfd, path, flags, mode       |
| close    | fd                             |
| exit     | status                         |
| getpid   | —                              |
| brk      | change data-segment size       |
| mmap     | memory mapping                 |

---

## 3. Minimal “Hello, world” (x86-64 Linux)

```asm
    mov  $1, %rax          # sys_write
    mov  $1, %rdi          # stdout
    lea  msg(%rip), %rsi
    mov  $14, %rdx         # length
    syscall

    mov  $60, %rax         # sys_exit
    xor  %rdi, %rdi        # status 0
    syscall

msg:
    .ascii "Hello, world!\n"
```

---

## 4. Error handling

On Linux a negative return value in the range −4095 … −1 indicates an error; the absolute value is the `errno` code. User-space C libraries convert this into the familiar −1 + `errno` convention.

---

## 5. Quick practice

1. Which register holds the system-call number on x86-64?
2. Which instruction performs a system call on RISC-V?
3. What does a return value of −2 typically mean after a Linux system call?
4. In the “Hello, world” example, why is `%rdi` set to 1?

<details>
<summary>Answers</summary>

1. `rax`
2. `ecall`
3. The error code `ENOENT` (No such file or directory) – absolute value 2.
4. File descriptor 1 is standard output (stdout).

</details>
