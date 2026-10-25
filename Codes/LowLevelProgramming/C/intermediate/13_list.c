/* Lesson 13 — Singly linked list
 * gcc -std=c17 -Wall -Wextra -pedantic -g 13_list.c -o 13_list
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
    int value;
    struct Node *next;
} Node;

static int push_front(Node **head, int value)
{
    Node *n = malloc(sizeof *n);
    if (!n) return 0;
    n->value = value;
    n->next = *head;
    *head = n;
    return 1;
}

static int pop_front(Node **head, int *out)
{
    if (!*head) return 0;
    Node *n = *head;
    *out = n->value;
    *head = n->next;
    free(n);
    return 1;
}

static void free_list(Node *head)
{
    while (head) {
        Node *next = head->next;
        free(head);
        head = next;
    }
}

int main(void)
{
    Node *head = NULL;
    for (int i = 1; i <= 5; i++) {
        push_front(&head, i);
    }
    int value;
    while (pop_front(&head, &value)) {
        printf("%d ", value);
    }
    printf("\n");
    free_list(head);
    return 0;
}
