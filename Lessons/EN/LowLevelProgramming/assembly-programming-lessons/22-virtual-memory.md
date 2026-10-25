# Lesson 22: Virtual Memory and Linux System Boundaries

## Learning objectives

- Explain virtual vs physical addresses at a working programmer’s level
- Use `mmap` / `munmap` for anonymous and file-backed mappings
- Recognize page faults and protection errors as signals (e.g. `SIGSEGV`)
- Relate page size and alignment to mapping APIs

## Prerequisites

Linux syscalls or POSIX from C, and a mental model of process address space.

## Virtual memory in one page

Each process sees a **virtual address space**. The kernel maps virtual pages to physical frames (or to files, or marks them inaccessible). Benefits:

- Isolation between processes
- Sparse address spaces
- Memory-mapped files and shared memory
- Demand paging (allocate on first touch)

A bad access—unmapped page or wrong protection—raises a signal (commonly `SIGSEGV`), not a polite C errno from the load instruction itself.

## `mmap` anonymous memory

```c
#include <sys/mman.h>

void *p = mmap(NULL, size,
               PROT_READ | PROT_WRITE,
               MAP_PRIVATE | MAP_ANONYMOUS,
               -1, 0);
if (p == MAP_FAILED) {
    perror("mmap");
    return -1;
}
/* use p */
munmap(p, size);
```

From Assembly you may call `mmap` via the C library (follow the ABI) or use the raw syscall numbers for your architecture—library calls are clearer for coursework.

## File-backed mapping

Map a file read-only and scan it without an explicit `read` loop:

```c
void *p = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
```

The kernel faults pages in as you touch them. Good for large read-mostly inputs; still handle empty files and `MAP_FAILED`.

## Page size

Common page size is 4 KiB on many systems (`sysconf(_SC_PAGESIZE)`). Mapping lengths and offsets for files are typically page-aligned for portable behavior. Huge pages exist but are out of scope here.

## Protection

| Flag | Meaning |
|------|---------|
| `PROT_READ` | Read |
| `PROT_WRITE` | Write |
| `PROT_EXEC` | Execute |

`mprotect` can change protection on existing regions (e.g. make a buffer non-executable after JIT—advanced topic).

## Practice

1. Map an anonymous region; write a pattern; read it back; `munmap`.
2. Map a file read-only; count bytes or lines by walking the mapping.
3. Touch memory past the end of a mapping under a debugger; observe `SIGSEGV`.
4. Call `sysconf(_SC_PAGESIZE)` from C and print it; discuss why allocators align to pages for large blocks.
5. Compare latency of cold vs warm access to a large mapped file (measurement optional).

## Review questions

1. What is the difference between a virtual address and a physical address from a user program’s perspective?
2. What does `MAP_FAILED` indicate?
3. Why might accessing unmapped memory not return an error code from the load itself?
4. Name one advantage of file-backed `mmap` over repeated `read` calls.

## Key ideas

User programs operate in virtual address spaces managed by the kernel. `mmap` is the portable way to request large regions and file views; illegal access becomes a signal. Align lengths and understand protection flags.
