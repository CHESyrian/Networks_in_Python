# Lesson 6.2 — Processes and Concurrency

**Module:** 6 – Operating Systems and Hardware Interaction  
**Chapter:** 23  
**Estimated Time:** 180–210 minutes  
**Level:** Intermediate → Advanced  

---

## Learning Objectives

By the end of this lesson you will be able to:

1. Define a process and list the principal pieces of state it comprises.
2. Describe the common process states and the transitions among them.
3. Explain process creation (fork/exec style) and termination.
4. Distinguish threads from processes and state the benefits of multithreading.
5. Outline what a context switch entails.
6. Explain the need for synchronisation and the basic role of locks, mutexes and semaphores.
7. List common inter-process communication mechanisms.

---

## Prerequisites

- Lesson 6.1
- Understanding of virtual memory and the stack from earlier modules

---

## 1. Processes and Process States

A **process** is an instance of a running program. It consists of:

- An address space (code, data, heap, stack)
- A set of registers (including the program counter)
- Open file descriptors and other kernel resources
- Credentials and security attributes
- One or more threads of execution

![Process state transitions](../diagrams/23-process-states.png)

Typical states:

| State       | Meaning |
|-------------|---------|
| New         | Being created |
| Ready       | Waiting to be assigned a CPU |
| Running     | Currently executing on a CPU |
| Blocked / Waiting | Waiting for an event (I/O, lock, \ldots) |
| Terminated  | Has finished or been killed |

---

## 2. Process Creation and Termination

On Unix-like systems the fundamental primitives are:

- `fork()` — creates a new process by duplicating the calling process
- `execve()` (and variants) — replaces the current address space with a new program
- `wait()` / `waitpid()` — parent reaps the exit status of a child
- `exit()` — terminates the calling process

The combination `fork` + `exec` is the classic way to launch a new program. Modern interfaces (`posix_spawn`, higher-level library routines) build on the same mechanisms.

When a process terminates, the kernel reclaims its memory, closes its file descriptors, and keeps a minimal *zombie* record until the parent collects the exit status.

---

## 3. Threads and Multithreading

A **thread** is a single sequential flow of control within a process. Multiple threads share the same address space and most kernel resources, but each has its own:

- Program counter and registers
- Stack
- Thread-local storage

Benefits:

- Cheaper creation and context switching than full processes
- Natural expression of concurrent activities inside one program
- Shared memory communication (with the attendant need for synchronisation)

Operating systems provide kernel-visible threads (one-to-one model); user-level threading libraries also exist but are less common for general-purpose code today.

---

## 4. Context Switching

A **context switch** is the act of saving the hardware state of the currently running thread/process and restoring the state of another.

It involves:

- Saving general-purpose registers, PC, stack pointer, status flags
- Switching address spaces (page-table base register) if the new thread belongs to a different process
- Updating kernel accounting and scheduler data structures
- Restoring the new context and resuming execution

Context switches are pure overhead; a major goal of scheduler design is to keep them infrequent enough while still meeting responsiveness and fairness goals.

---

## 5. CPU Scheduling

The **scheduler** decides which ready thread runs next on each CPU.

Common policies (simplified):

- Round-robin with time quanta
- Priority-based scheduling (static or dynamic)
- Completely Fair Scheduler (CFS) used by Linux — approximates ideal fair sharing
- Real-time policies (FIFO, Round-Robin) for latency-sensitive tasks

Modern schedulers are also NUMA-aware and try to preserve cache affinity.

---

## 6. Synchronisation and Race Conditions

When two threads share mutable state, the outcome of concurrent accesses can depend on the precise interleaving of instructions — a **race condition**.

**Critical sections** must be executed atomically with respect to one another. The classic tools are:

- **Locks / mutexes** — only one thread may hold the lock at a time
- **Semaphores** — generalised counters for signalling and resource counting
- **Condition variables** — wait for a predicate to become true
- Atomic instructions and memory-ordering primitives for lock-free programming

Incorrect synchronisation produces subtle, non-reproducible bugs; excessive synchronisation destroys scalability.

---

## 7. Inter-Process Communication (IPC)

Processes that do not share an address space need explicit IPC mechanisms:

| Mechanism            | Characteristics |
|----------------------|-----------------|
| Pipes / FIFOs        | Byte streams, unidirectional or named |
| Unix domain sockets  | Flexible, local |
| Shared memory        | Fastest, requires explicit synchronisation |
| Message queues       | Structured messages |
| Signals              | Asynchronous notifications |
| Memory-mapped files  | Sharing via the file system |

The choice depends on performance, synchronisation needs, and whether the communicating parties are related.

---

## Key Terms

| Term            | Definition |
|-----------------|------------|
| Process         | Instance of a program with its own address space and resources |
| Thread          | Sequential flow of control within a process |
| Context switch  | Saving and restoring processor state to change the running thread |
| Race condition  | Outcome depends on interleaving of concurrent accesses |
| Mutex / lock    | Mutual-exclusion primitive |
| Semaphore       | Counter used for signalling or resource management |
| IPC             | Mechanisms for communication between processes |

---

## Formative Exercises

### Exercise 1
What is the essential difference between a process and a thread?

**Answer**  
Processes have separate address spaces; threads within the same process share an address space (and most other resources) but have separate registers and stacks.

### Exercise 2
Why does `fork` followed by `exec` create a new program, while `fork` alone does not?

**Answer**  
`fork` duplicates the existing address space; `exec` replaces that address space with the text and data of a different executable.

### Exercise 3
Give one reason a context switch between two threads of the same process is cheaper than a context switch between two different processes.

**Answer**  
The address space (page tables) does not need to be changed, so TLB invalidation and the associated performance loss can be avoided or reduced.

### Exercise 4 (deeper)
Two threads increment a shared counter with the non-atomic statement `counter++`. Explain why the final value may be smaller than expected.

**Answer**  
`counter++` typically comprises a load, an add and a store. If both threads load the same value before either stores, one of the increments is lost.

### Exercise 5 (deeper)
Why are spin-locks generally inappropriate for long critical sections on a single-processor system, yet sometimes useful on multiprocessors?

**Answer**  
On a uniprocessor a spinning thread wastes the only CPU while the lock holder cannot run. On a multiprocessor the lock holder may be executing on another core, so a short spin can be cheaper than a full sleep/wakeup cycle.

---

## Summary

- A process is the unit of isolation and resource ownership; a thread is the unit of scheduling inside a process.
- Creation, termination, scheduling and context switching are core kernel services.
- Concurrent access to shared state requires explicit synchronisation to avoid race conditions.
- IPC mechanisms allow processes to cooperate without sharing an address space.

---

## Next Lesson

**Lesson 6.3 — Boot Process and System Initialization**  
We follow the machine from power-on through firmware, bootloader, kernel initialisation and the start of user space.

---

*End of Lesson 6.2*
