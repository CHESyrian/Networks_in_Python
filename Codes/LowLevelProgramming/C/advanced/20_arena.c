/* Lesson 20 — Bump / arena allocator
 * gcc -std=c17 -Wall -Wextra -pedantic -g 20_arena.c -o 20_arena
 */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    unsigned char *base;
    size_t capacity;
    size_t offset;
} Arena;

static size_t align_up(size_t value, size_t align)
{
    return (value + align - 1) & ~(align - 1);
}

static int arena_init(Arena *a, size_t capacity)
{
    a->base = malloc(capacity);
    if (!a->base) return -1;
    a->capacity = capacity;
    a->offset = 0;
    return 0;
}

static void *arena_alloc(Arena *a, size_t size, size_t align)
{
    size_t aligned = align_up(a->offset, align);
    if (size > a->capacity || aligned > a->capacity - size) return NULL;
    void *p = a->base + aligned;
    a->offset = aligned + size;
    return p;
}

static void arena_reset(Arena *a) { a->offset = 0; }

static void arena_destroy(Arena *a)
{
    free(a->base);
    a->base = NULL;
    a->capacity = a->offset = 0;
}

typedef struct Node {
    int value;
    struct Node *left;
    struct Node *right;
} Node;

static Node *node_new(Arena *a, int value)
{
    Node *n = arena_alloc(a, sizeof *n, _Alignof(Node));
    if (!n) return NULL;
    n->value = value;
    n->left = n->right = NULL;
    return n;
}

int main(void)
{
    Arena arena;
    if (arena_init(&arena, 4096) != 0) return 1;

    Node *root = node_new(&arena, 10);
    root->left = node_new(&arena, 5);
    root->right = node_new(&arena, 15);
    printf("tree: %d (%d, %d)\n", root->value, root->left->value, root->right->value);
    printf("arena used %zu / %zu\n", arena.offset, arena.capacity);

    arena_reset(&arena); /* all nodes invalid */
    printf("after reset offset=%zu\n", arena.offset);

    arena_destroy(&arena);
    return 0;
}
