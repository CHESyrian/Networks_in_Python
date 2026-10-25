/* Lesson 6 — Arrays and strings
 * gcc -std=c17 -Wall -Wextra -pedantic 06_arrays.c -o 06_arrays
 */
#include <stdio.h>
#include <string.h>

int main(void)
{
    int scores[5] = {82, 91, 76, 88, 95};
    int sum = 0;
    int min = scores[0], max = scores[0];
    for (int i = 0; i < 5; i++) {
        sum += scores[i];
        if (scores[i] < min) min = scores[i];
        if (scores[i] > max) max = scores[i];
    }
    printf("sum=%d min=%d max=%d avg=%.1f\n",
           sum, min, max, sum / 5.0);

    char name[40] = "Ada";
    strncat(name, " Lovelace", sizeof name - strlen(name) - 1);
    printf("Name: %s (len=%zu)\n", name, strlen(name));
    return 0;
}
