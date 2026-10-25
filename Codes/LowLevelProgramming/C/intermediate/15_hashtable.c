/* Lesson 15 — Simple string→int hash table (separate chaining)
 * gcc -std=c17 -Wall -Wextra -pedantic -g 15_hashtable.c -o 15_hashtable
 * Table owns key copies.
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Entry {
    char *key;
    int value;
    struct Entry *next;
} Entry;

typedef struct {
    Entry **buckets;
    size_t bucket_count;
    size_t size;
} HashTable;

static size_t hash_text(const char *text, size_t bucket_count)
{
    size_t h = 5381;
    for (const unsigned char *p = (const unsigned char *)text; *p; p++) {
        h = h * 33u + *p;
    }
    return h % bucket_count;
}

static int ht_init(HashTable *t, size_t buckets)
{
    t->buckets = calloc(buckets, sizeof *t->buckets);
    if (!t->buckets) return -1;
    t->bucket_count = buckets;
    t->size = 0;
    return 0;
}

static int ht_put(HashTable *t, const char *key, int value)
{
    size_t i = hash_text(key, t->bucket_count);
    for (Entry *e = t->buckets[i]; e; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            e->value = value;
            return 0;
        }
    }
    Entry *e = malloc(sizeof *e);
    if (!e) return -1;
    e->key = malloc(strlen(key) + 1);
    if (!e->key) {
        free(e);
        return -1;
    }
    memcpy(e->key, key, strlen(key) + 1);
    e->value = value;
    e->next = t->buckets[i];
    t->buckets[i] = e;
    t->size++;
    return 0;
}

static int ht_get(const HashTable *t, const char *key, int *out)
{
    size_t i = hash_text(key, t->bucket_count);
    for (Entry *e = t->buckets[i]; e; e = e->next) {
        if (strcmp(e->key, key) == 0) {
            *out = e->value;
            return 1;
        }
    }
    return 0;
}

static void ht_destroy(HashTable *t)
{
    for (size_t i = 0; i < t->bucket_count; i++) {
        Entry *e = t->buckets[i];
        while (e) {
            Entry *next = e->next;
            free(e->key);
            free(e);
            e = next;
        }
    }
    free(t->buckets);
    t->buckets = NULL;
    t->bucket_count = t->size = 0;
}

int main(void)
{
    HashTable t;
    if (ht_init(&t, 16) != 0) return 1;
    ht_put(&t, "apple", 3);
    ht_put(&t, "banana", 5);
    ht_put(&t, "apple", 4); /* update */

    int v;
    if (ht_get(&t, "apple", &v)) printf("apple=%d\n", v);
    if (ht_get(&t, "banana", &v)) printf("banana=%d\n", v);
    if (!ht_get(&t, "cherry", &v)) printf("cherry=missing\n");

    ht_destroy(&t);
    return 0;
}
