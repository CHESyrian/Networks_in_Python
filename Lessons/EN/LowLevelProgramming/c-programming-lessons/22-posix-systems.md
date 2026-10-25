# Lesson 22: POSIX Systems Programming

## Learning objectives

- Use file descriptors alongside stdio, and know when to prefer each
- Handle partial `read`/`write` and interruptible system calls
- Install minimal, async-signal-safe signal handlers
- Explain `fork`/`exec`/`wait` at a conceptual level
- Map files or anonymous memory with `mmap` where appropriate

## Prerequisites

Solid C, error handling, and comfort with Linux/Unix command-line tools.

## File descriptors vs `FILE *`

| API | Buffering | Typical use |
|-----|-----------|-------------|
| `open`/`read`/`write`/`close` | Unbuffered (your buffers) | Fine control, non-files, large binary I/O |
| `fopen`/`fread`/`fprintf`/`fclose` | User-space buffering | Text, formatted I/O |

Mixing them on the same descriptor requires care (`fflush`, or avoid mixing).

```c
#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>

int copy_fd(int in, int out)
{
    char buf[8192];
    for (;;) {
        ssize_t n = read(in, buf, sizeof buf);
        if (n < 0) {
            if (errno == EINTR) {
                continue;   /* interrupted by signal; retry */
            }
            return -1;
        }
        if (n == 0) {
            return 0;       /* EOF */
        }
        size_t off = 0;
        while (off < (size_t)n) {
            ssize_t w = write(out, buf + off, (size_t)n - off);
            if (w < 0) {
                if (errno == EINTR) {
                    continue;
                }
                return -1;
            }
            off += (size_t)w;
        }
    }
}
```

Always handle **partial writes** and **EINTR**.

## Signals

Keep handlers minimal. Prefer setting a flag of type `volatile sig_atomic_t` and returning. Calling non-async-signal-safe functions (including most of stdio and `malloc`) from a handler is unsafe.

```c
static volatile sig_atomic_t got_sigint = 0;

static void on_sigint(int signo)
{
    (void)signo;
    got_sigint = 1;
}

/* in main: */
struct sigaction sa = {0};
sa.sa_handler = on_sigint;
sigaction(SIGINT, &sa, NULL);

while (!got_sigint) {
    /* work */
}
```

## Processes (overview)

- `fork` — duplicate the process
- `exec*` — replace the image with a new program
- `wait` / `waitpid` — reap children and collect status

Understanding these is enough for many tools; shells and supervisors build on the same primitives. Always check return values; handle `ECHILD` and signals around `wait`.

## `mmap`

```c
#include <sys/mman.h>
#include <sys/stat.h>

struct stat st;
fstat(fd, &st);
void *p = mmap(NULL, (size_t)st.st_size, PROT_READ, MAP_PRIVATE, fd, 0);
if (p == MAP_FAILED) {
    perror("mmap");
    return -1;
}
/* read-only scan of the file via p */
munmap(p, (size_t)st.st_size);
```

Useful for large read-mostly files and some shared-memory patterns. Page size and alignment matter; errors surface as signals on bad access.

## Practice

1. Implement file copy using only POSIX `open`/`read`/`write`/`close`; handle `EINTR` and partial writes.
2. Install a `SIGINT` handler that sets a flag; exit the main loop cleanly and report how many iterations ran.
3. Map a file read-only with `mmap` and count lines without using `read` in a loop.
4. Spawn a child with `fork` that runs `/bin/echo` via `execlp`; parent waits and prints the exit status.
5. Document three differences between `FILE *` and file descriptors for your own future reference.

## Review questions

1. Why might `write` return a positive count smaller than requested?
2. What is safe to do inside a signal handler?
3. What does `MAP_FAILED` indicate?
4. Why must parents `wait` on children?

## Key ideas

POSIX APIs expose the OS directly: check every return, handle partial I/O and `EINTR`, keep signal handlers trivial, and choose stdio vs descriptors deliberately.
