/* Lesson 10 — Multi-file example
 * gcc -std=c17 -Wall -Wextra -pedantic 10_main.c 10_math_utils.c -o 10_app
 */
#include <stdio.h>
#include "10_math_utils.h"

int main(void)
{
    printf("%d\n", clamp_int(120, 0, 100));
    printf("%d\n", clamp_int(-5, 0, 100));
    return 0;
}
