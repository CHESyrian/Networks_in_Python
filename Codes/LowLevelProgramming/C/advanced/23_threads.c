/* Lesson 23 — Mutex-protected counter (C11 threads)
 * gcc -std=c17 -Wall -Wextra -pedantic -g 23_threads.c -o 23_threads -pthread
 *
 * If <threads.h> is unavailable, this file uses pthread as fallback via macro.
 */
#if __has_include(<threads.h>)
#include <threads.h>
#define USE_C11_THREADS 1
#else
#include <pthread.h>
#define USE_C11_THREADS 0
#endif

#include <stdio.h>

static long counter;
#if USE_C11_THREADS
static mtx_t lock;

static int worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < 100000; i++) {
        mtx_lock(&lock);
        counter++;
        mtx_unlock(&lock);
    }
    return 0;
}

int main(void)
{
    thrd_t t1, t2;
    mtx_init(&lock, mtx_plain);
    thrd_create(&t1, worker, NULL);
    thrd_create(&t2, worker, NULL);
    thrd_join(t1, NULL);
    thrd_join(t2, NULL);
    mtx_destroy(&lock);
    printf("counter=%ld (expect 200000)\n", counter);
    return counter == 200000 ? 0 : 1;
}
#else
static pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

static void *worker(void *arg)
{
    (void)arg;
    for (int i = 0; i < 100000; i++) {
        pthread_mutex_lock(&lock);
        counter++;
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(void)
{
    pthread_t t1, t2;
    pthread_create(&t1, NULL, worker, NULL);
    pthread_create(&t2, NULL, worker, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("counter=%ld (expect 200000)\n", counter);
    return counter == 200000 ? 0 : 1;
}
#endif
