/*
 * Chapter 05 worked solution A.
 */
#include <pthread.h>
#include "counter.h"

static long counter;
static pthread_mutex_t counter_lock = PTHREAD_MUTEX_INITIALIZER;

static void *count_worker(void *arg) {
    int times = *(int *)arg;
    for (int i = 0; i < times; i++) {
        pthread_mutex_lock(&counter_lock);
        counter++;
        pthread_mutex_unlock(&counter_lock);
    }
    return NULL;
}

long locked_count(int nthreads, int per_thread) {
    pthread_t tids[16];
    counter = 0;
    for (int i = 0; i < nthreads; i++)
        pthread_create(&tids[i], NULL, count_worker, &per_thread);  /* read-only: safe to share */
    for (int i = 0; i < nthreads; i++)
        pthread_join(tids[i], NULL);
    return counter;
}
