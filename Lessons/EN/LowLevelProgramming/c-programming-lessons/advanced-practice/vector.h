#ifndef ADVANCED_VECTOR_H
#define ADVANCED_VECTOR_H

#include <stddef.h>

typedef struct {
    int *data;
    size_t length;
    size_t capacity;
} IntVector;

int vector_init(IntVector *vector, size_t initial_capacity);
int vector_push(IntVector *vector, int value);
int vector_pop(IntVector *vector, int *out_value);
const int *vector_get(const IntVector *vector, size_t index);
void vector_free(IntVector *vector);

#endif
