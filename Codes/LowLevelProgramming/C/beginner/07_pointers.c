/* Lesson 7 — Pointers and dynamic memory
 * Build: gcc -std=c17 -Wall -Wextra -pedantic -g 07_pointers.c -o 07_pointers
 * Optional: add -fsanitize=address,undefined
 */
#include <stdio.h>
#include <stdlib.h>

void swap(int *left, int *right)
{
    int temporary = *left;
    *left = *right;
    *right = temporary;
}

int main(void)
{
    int number = 42;
    int *pointer = &number;

    printf("Value:           %d\n", number);
    printf("Address:         %p\n", (void *)pointer);
    printf("Through pointer: %d\n", *pointer);

    *pointer = 50;
    printf("Updated value:   %d\n", number);

    int a = 3, b = 7;
    swap(&a, &b);
    printf("After swap: %d %d\n", a, b);

    size_t count = 5;
    int *values = malloc(count * sizeof *values);
    if (values == NULL) {
        printf("Allocation failed.\n");
        return 1;
    }

    for (size_t i = 0; i < count; i++) {
        values[i] = (int)i * 2;
        printf("%d ", values[i]);
    }
    printf("\n");

    free(values);
    values = NULL;
    return 0;
}
