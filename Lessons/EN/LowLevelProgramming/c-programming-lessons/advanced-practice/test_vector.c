#include "vector.h"

#include <assert.h>
#include <stddef.h>
#include <stdio.h>

static void test_empty_vector(void)
{
    IntVector vector;
    assert(vector_init(&vector, 0));
    assert(vector.length == 0);
    assert(vector.capacity == 0);
    assert(vector_get(&vector, 0) == NULL);
    vector_free(&vector);
    assert(vector.data == NULL);
}

static void test_growth_and_indexing(void)
{
    IntVector vector;
    assert(vector_init(&vector, 1));
    for (int i = 0; i < 100; i++) {
        assert(vector_push(&vector, i * i));
    }
    assert(vector.length == 100);
    for (size_t i = 0; i < vector.length; i++) {
        const int *value = vector_get(&vector, i);
        assert(value != NULL && *value == (int)(i * i));
    }
    assert(vector_get(&vector, vector.length) == NULL);
    vector_free(&vector);
}

static void test_lifo_pop(void)
{
    IntVector vector;
    int value = 0;
    assert(vector_init(&vector, 2));
    assert(vector_push(&vector, 10));
    assert(vector_push(&vector, 20));
    assert(vector_pop(&vector, &value) && value == 20);
    assert(vector_pop(&vector, &value) && value == 10);
    assert(!vector_pop(&vector, &value));
    assert(vector.length == 0);
    vector_free(&vector);
}

static void test_invalid_arguments(void)
{
    int value = 0;
    assert(!vector_init(NULL, 4));
    assert(!vector_push(NULL, 1));
    assert(!vector_pop(NULL, &value));
    assert(!vector_pop(NULL, NULL));
    assert(vector_get(NULL, 0) == NULL);
    vector_free(NULL);
}

int main(void)
{
    test_empty_vector();
    test_growth_and_indexing();
    test_lifo_pop();
    test_invalid_arguments();
    puts("C advanced practice tests: PASS");
    return 0;
}
