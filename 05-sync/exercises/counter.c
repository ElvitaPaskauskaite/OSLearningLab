/*
 * Chapter 05 exercise A: fix a race with a mutex.   Test with: make check
 */
#include <pthread.h>
#include "counter.h"

static long counter;
static pthread_mutex_t counter_lock = PTHREAD_MUTEX_INITIALIZER;

static void *count_worker(void *arg) {
    int times = *(int *)arg;
    /* TODO: loop `times` times; each time lock counter_lock,
     * do counter++, unlock it. */
    (void)times;
    return NULL;
}

long locked_count(int nthreads, int per_thread) {
    pthread_t tids[16];
    counter = 0;
    /* TODO: create nthreads threads running count_worker, each given
     * &per_thread; join them all; return counter. */
    (void)tids; (void)nthreads; (void)per_thread; (void)count_worker;
    (void)counter_lock;
    return counter;
}
