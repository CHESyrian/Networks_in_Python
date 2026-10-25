/* Lesson 5 — Functions
 * Build: gcc -std=c17 -Wall -Wextra -pedantic 05_functions.c -o 05_functions
 */
#include <stdio.h>

int square(int value)
{
    return value * value;
}

int maximum(int first, int second)
{
    return first > second ? first : second;
}

void print_line(char symbol, int count)
{
    for (int i = 0; i < count; i++) {
        putchar(symbol);
    }
    putchar('\n');
}

int main(void)
{
    printf("square(6)  = %d\n", square(6));
    printf("maximum(8, 13) = %d\n", maximum(8, 13));
    print_line('-', 40);
    return 0;
}
