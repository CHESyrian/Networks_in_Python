/* Lesson 12 — Dynamic integer vector
 * gcc -std=c17 -Wall -Wextra -pedantic -g 12_vector.c -o 12_vector
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int *data;
    size_t length;
    size_t capacity;
} IntVector;

static int vector_init(IntVector *v)
{
    v->data = NULL;
    v->length = 0;
    v->capacity = 0;
    return 0;
}

static int vector_push(IntVector *v, int value)
{
    if (v->length == v->capacity) {
        size_t new_cap = v->capacity == 0 ? 4 : v->capacity * 2;
        int *tmp = realloc(v->data, new_cap * sizeof *tmp);
        if (!tmp) return -1;
        v->data = tmp;
        v->capacity = new_cap;
    }
    v->data[v->length++] = value;
    return 0;
}

static void vector_free(IntVector *v)
{
    free(v->data);
    v->data = NULL;
    v->length = v->capacity = 0;
}

int main(void)
{
    IntVector v;
    vector_init(&v);
    for (int i = 0; i < 10; i++) {
        if (vector_push(&v, i * i) != 0) {
            fprintf(stderr, "oom\n");
            vector_free(&v);
            return 1;
        }
    }
    for (size_t i = 0; i < v.length; i++) {
        printf("%d ", v.data[i]);
    }
    printf("\nlength=%zu capacity=%zu\n", v.length, v.capacity);
    vector_free(&v);
    return 0;
}
