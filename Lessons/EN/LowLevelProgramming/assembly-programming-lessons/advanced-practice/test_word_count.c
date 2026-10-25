#include <assert.h>
#include <stddef.h>
#include <stdio.h>

size_t count_ascii_words(const unsigned char *buffer, size_t length);

static void check(const char *text, size_t expected)
{
    size_t length = 0;
    while (text[length] != '\0') {
        length++;
    }
    assert(count_ascii_words((const unsigned char *)text, length) == expected);
}

int main(void)
{
    check("", 0);
    check("hello", 1);
    check("hello world", 2);
    check("  multiple---separators  ", 2);
    check("A1 B2 C3", 3);
    check("123 !?", 0);
    check("one\ntwo\tTHREE", 3);

    const unsigned char embedded_nul[] = {'a', 'b', '\0', 'c', 'd'};
    assert(count_ascii_words(embedded_nul, sizeof embedded_nul) == 2);
    puts("Assembly advanced practice tests: PASS");
    return 0;
}
