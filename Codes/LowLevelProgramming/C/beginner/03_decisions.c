/* Lesson 3 — Operators and decisions
 * gcc -std=c17 -Wall -Wextra -pedantic 03_decisions.c -o 03_decisions
 */
#include <stdio.h>

int main(void)
{
    int score;
    printf("Score (0-100): ");
    if (scanf("%d", &score) != 1) {
        printf("Invalid input.\n");
        return 1;
    }

    if (score >= 90) {
        printf("Grade A\n");
    } else if (score >= 80) {
        printf("Grade B\n");
    } else if (score >= 70) {
        printf("Grade C\n");
    } else {
        printf("Keep practicing\n");
    }

    int a = 17, b = 5;
    printf("%d / %d = %d remainder %d\n", a, b, a / b, a % b);
    printf("%d is %s\n", a, (a % 2 == 0) ? "even" : "odd");
    return 0;
}
