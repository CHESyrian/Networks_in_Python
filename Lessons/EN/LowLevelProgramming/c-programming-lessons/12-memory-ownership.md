# Lesson 12: Dynamic Memory and Ownership

## Learning objectives

- Allocate with clear size expressions and null checks
- Resize with `realloc` without losing the original pointer on failure
- Document ownership: who allocates, who frees, when lifetime ends
- Structure cleanup paths for functions that acquire multiple resources
- Implement a dynamic vector with capacity growth

## Prerequisites

Lesson 7 and Lesson 11.

## Safe allocation patterns

```c
int *values = malloc(count * sizeof *values);
if (values == NULL) {
    return ERROR_OUT_OF_MEMORY;
}
```

Prefer `sizeof *values` over repeating the type name — if the type changes, the expression stays correct.

Before multiplying, consider overflow:

```c
if (count > SIZE_MAX / sizeof *values) {
    return ERROR_OVERFLOW;
}
```

`calloc(count, sizeof *values)` zero-fills and can be clearer when zeros are required.

## Resizing with `realloc`

Never overwrite the only pointer with `realloc`’s result before checking success:

```c
int *temporary = realloc(values, new_count * sizeof *values);
if (temporary == NULL) {
    /* original block is still valid */
    free(values);
    return ERROR_OUT_OF_MEMORY;
}
values = temporary;
```

- On success: old pointer is invalid; use the new one.
- On failure: old pointer remains valid; the block is unchanged.

## Ownership contract

Document every pointer that crosses a function boundary:

```c
/* Creates a heap copy of text.
 * On success the caller owns the result and must free it.
 * Returns NULL on allocation failure. */
char *duplicate_text(const char *text);
```

Review questions for every allocation:

- Who allocates this object?
- Who frees it?
- Can the function return `NULL`?
- Is the object still valid after resize or move?
- Can two owners free the same object? (They must not.)

Transfer of ownership should be obvious from the API name and comments (`create`, `duplicate`, `destroy`, `release`).

## Cleanup paths

When a function acquires several resources, centralize cleanup:

```c
int load_file(const char *path, char **out_buffer, size_t *out_size)
{
    FILE *file = NULL;
    char *buffer = NULL;
    long size;

    file = fopen(path, "rb");
    if (file == NULL) {
        goto fail;
    }
    if (fseek(file, 0, SEEK_END) != 0) {
        goto fail;
    }
    size = ftell(file);
    if (size < 0) {
        goto fail;
    }
    rewind(file);

    buffer = malloc((size_t)size + 1);
    if (buffer == NULL) {
        goto fail;
    }
    if (fread(buffer, 1, (size_t)size, file) != (size_t)size) {
        goto fail;
    }
    buffer[size] = '\0';
    fclose(file);

    *out_buffer = buffer;
    *out_size = (size_t)size;
    return 0;

fail:
    free(buffer);
    if (file != NULL) {
        fclose(file);
    }
    return -1;
}
```

`goto cleanup` is a standard, clear pattern for error handling in C. It is not unstructured looping.

## Dynamic vector sketch

```c
typedef struct {
    int *data;
    size_t length;
    size_t capacity;
} IntVector;

int vector_init(IntVector *v);
int vector_push(IntVector *v, int value);
void vector_free(IntVector *v);
```

Grow capacity (e.g. double) when `length == capacity`. Always leave the vector in a valid state on failure.

## Practice

1. Implement a dynamic integer vector with `init`, `push`, `pop`, `get`, and `free`.
2. Add ownership comments for every pointer in the API.
3. Use AddressSanitizer to catch a deliberate use-after-free, then fix it.
4. Implement `duplicate_text` with correct ownership transfer.
5. Write a function that opens two files and allocates a buffer; use a single cleanup path.

## Review questions

1. Why must you not write `p = realloc(p, n)` without a temporary?
2. What does “caller owns the result” mean in practice?
3. When is `goto cleanup` appropriate?
4. What invariant should a vector maintain after a failed `push`?

## Key ideas

Allocation is easy; ownership is the hard part. Document who frees what, check every allocation, and keep failure paths from leaking or double-freeing.
