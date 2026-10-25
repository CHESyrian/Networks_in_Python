/* Lesson 2 — Variables, types, input/output
 * Build: gcc -std=c17 -Wall -Wextra -pedantic 02_variables.c -o 02_variables
 */
#include <stdio.h>

int main(void)
{
    int age = 20;
    double temperature = 21.5;
    char initial = 'A';

    printf("Age: %d\n", age);
    printf("Temperature: %.1f\n", temperature);
    printf("Initial: %c\n", initial);

    int year;
    printf("What year were you born? ");
    if (scanf("%d", &year) != 1) {
        printf("Please enter a whole number.\n");
        return 1;
    }
    printf("You entered %d.\n", year);
    return 0;
}
