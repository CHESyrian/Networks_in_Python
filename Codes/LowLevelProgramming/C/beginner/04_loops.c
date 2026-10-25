/* Lesson 4 — Loops
 * gcc -std=c17 -Wall -Wextra -pedantic 04_loops.c -o 04_loops
 */
#include <stdio.h>

int main(void)
{
    printf("1 to 10:\n");
    for (int i = 1; i <= 10; i++) {
        printf("%d ", i);
    }
    printf("\n");

    int sum = 0;
    for (int n = 1; n <= 100; n++) {
        sum += n;
    }
    printf("Sum 1..100 = %d\n", sum);

    printf("Multiplication table (1..5):\n");
    for (int r = 1; r <= 5; r++) {
        for (int c = 1; c <= 5; c++) {
            printf("%4d", r * c);
        }
        printf("\n");
    }
    return 0;
}
