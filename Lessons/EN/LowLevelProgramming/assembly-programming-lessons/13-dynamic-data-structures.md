# Lesson 13: Dynamic Data Structures

## Learning objectives

- Allocate and free memory via C library (`malloc`/`free`) from Assembly
- Build a simple linked-list node structure in memory
- Maintain head pointers and update them through registers
- Document ownership the same way you would in C

## Calling malloc and free

```asm
default rel
extern malloc
extern free

; rdi = size in bytes → rax = pointer or NULL
    mov  rdi, 24
    call malloc
    test rax, rax
    jz   .oom
```

Respect the ABI: stack aligned, caller-saved registers may be clobbered.

## Node layout example

```text
offset 0:  value  (dq)
offset 8:  next   (dq)   ; pointer
size = 16
```

Allocate a node, fill fields, swing the head pointer. On failure leave the list unchanged.

## Freeing a list

Walk nodes, save `next` before `free`, stop at NULL. Never dereference after free.

## Practice

1. Implement `push_front` and `pop_front` for a singly linked list of integers.
2. Implement `free_list`.
3. Build a stack on top of the list API.
4. Call the list from a small C `main` that prints values after several pushes.

## Review questions

1. Which register receives the size argument to `malloc`?
2. Why save `next` before calling `free` on the current node?
3. How do you represent `Node **` when the head lives in C or in a global?
4. What should happen to the list if `malloc` fails mid-operation?

## Key ideas

Dynamic structures in Assembly use the same ownership rules as C. Allocate, link, unlink, free — and check every allocation.
