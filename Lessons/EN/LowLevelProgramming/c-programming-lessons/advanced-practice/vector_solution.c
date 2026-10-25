#include "vector.h"

#include <stdint.h>
#include <stdlib.h>

int vector_init(IntVector *vector, size_t initial_capacity)
{
    if (vector == NULL) {
        return 0;
    }

    vector->data = NULL;
    vector->length = 0;
    vector->capacity = 0;

    if (initial_capacity == 0) {
        return 1;
    }
    if (initial_capacity > SIZE_MAX / sizeof *vector->data) {
        return 0;
    }

    vector->data = malloc(initial_capacity * sizeof *vector->data);
    if (vector->data == NULL) {
        return 0;
    }
    vector->capacity = initial_capacity;
    return 1;
}

int vector_push(IntVector *vector, int value)
{
    if (vector == NULL) {
        return 0;
    }
    if (vector->length == vector->capacity) {
        size_t new_capacity = vector->capacity == 0 ? 4 : vector->capacity * 2;
        if (new_capacity < vector->capacity ||
            new_capacity > SIZE_MAX / sizeof *vector->data) {
            return 0;
        }
        int *new_data = realloc(vector->data,
                                new_capacity * sizeof *vector->data);
        if (new_data == NULL) {
            return 0;
        }
        vector->data = new_data;
        vector->capacity = new_capacity;
    }
    vector->data[vector->length++] = value;
    return 1;
}

int vector_pop(IntVector *vector, int *out_value)
{
    if (vector == NULL || out_value == NULL || vector->length == 0) {
        return 0;
    }
    *out_value = vector->data[--vector->length];
    return 1;
}

const int *vector_get(const IntVector *vector, size_t index)
{
    if (vector == NULL || index >= vector->length) {
        return NULL;
    }
    return &vector->data[index];
}

void vector_free(IntVector *vector)
{
    if (vector == NULL) {
        return;
    }
    free(vector->data);
    vector->data = NULL;
    vector->length = 0;
    vector->capacity = 0;
}
