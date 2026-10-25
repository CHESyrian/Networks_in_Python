# Lesson 13: Linked Lists, Stacks, and Queues

## Learning objectives

- Implement a singly linked list with push/pop at the front
- Free an entire list without use-after-free
- Build stack (LIFO) and queue (FIFO) abstractions
- Choose between linked and array-backed implementations
- Reason about time complexity of common operations

## Prerequisites

Lessons 11–12. Comfortable with pointers-to-pointers and ownership.

## Singly linked lists

A node holds data and a link to the next node:

```c
typedef struct Node {
    int value;
    struct Node *next;
} Node;
```

Insert at the front in constant time:

```c
int push_front(Node **head, int value)
{
    Node *node = malloc(sizeof *node);
    if (node == NULL) {
        return 0;
    }
    node->value = value;
    node->next = *head;
    *head = node;
    return 1;
}
```

`Node **` is required when the function may change the caller’s head pointer (empty list → first node, or replace head on pop).

### Traversal and cleanup

```c
void free_list(Node *head)
{
    while (head != NULL) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}
```

Save `next` before freeing the current node. Never touch a node after it is freed.

### Pop front

```c
int pop_front(Node **head, int *out_value)
{
    if (*head == NULL) {
        return 0;
    }
    Node *node = *head;
    *out_value = node->value;
    *head = node->next;
    free(node);
    return 1;
}
```

## Stack and queue concepts

| Structure | Order | Typical ops |
|-----------|--------|-------------|
| Stack | LIFO | `push`, `pop`, `top` |
| Queue | FIFO | `enqueue`, `dequeue`, `front` |

A linked-list stack is just push/pop at the front.

A queue should keep both **front** and **back** pointers so enqueue at the back stays O(1):

```c
typedef struct {
    Node *front;
    Node *back;
} Queue;
```

For many workloads a **circular array** (ring buffer) is more cache-friendly than a linked list. Prefer arrays when the maximum size is known or growth is rare.

## Complexity (singly linked list)

| Operation | Typical complexity |
|-----------|-------------------|
| Insert / remove at front | O(1) |
| Insert at back (no tail pointer) | O(n) |
| Find a value | O(n) |
| Access by index | O(n) |

## Cycle detection (interview classic)

Floyd’s algorithm uses two pointers moving at different speeds:

```c
int has_cycle(const Node *head)
{
    const Node *slow = head;
    const Node *fast = head;
    while (fast != NULL && fast->next != NULL) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast) {
            return 1;
        }
    }
    return 0;
}
```

## Practice

1. Implement `pop_front` that returns success and writes the value through an output parameter.
2. Implement a queue with front and back pointers; include `enqueue`, `dequeue`, and `free_queue`.
3. Detect a cycle with slow/fast pointers.
4. Implement an array-backed stack with capacity growth; compare it to the linked version.
5. Write a function that reverses a singly linked list in place.

## Review questions

1. Why does `push_front` take `Node **`?
2. What must you save before `free(head)` in a list walk?
3. When is an array-backed queue preferable to a linked queue?
4. What is the complexity of searching for a value in a singly linked list?

## Key ideas

Linked structures trade random-access speed for flexible insertion. Always define ownership of each node, free carefully, and pick the representation that matches the access pattern.
