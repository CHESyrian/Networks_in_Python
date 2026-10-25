#include <stdio.h>
#include <stdint.h>

uint64_t popcount64(uint64_t x);

int main(void)
{
    printf("%lu\n", (unsigned long)popcount64(0));
    printf("%lu\n", (unsigned long)popcount64(1));
    printf("%lu\n", (unsigned long)popcount64(0xF0));
    printf("%lu\n", (unsigned long)popcount64(UINT64_MAX));
    return 0;
}
