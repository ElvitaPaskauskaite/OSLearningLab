/*
 * Chapter 04 exercises: create, pass arguments, join.   Test with: make check
 * Contracts are in include/threads.h.
 */
#include <pthread.h>
#include "threads.h"

/* --- A: fill_squares ---------------------------------------------------- */

struct square_job {
    int  k;          /* this thread's number */
    int *results;    /* shared output array  */
};

static void *square_worker(void *arg) {
    /* TODO: cast arg to struct square_job *, then results[k] = k * k */
    (void)arg;
    return NULL;
}

void fill_squares(int *results, int nthreads) {
    /* TODO: arrays pthread_t tids[MAX_THREADS] and struct square_job
     * jobs[MAX_THREADS]; create each thread with &jobs[i]; then join all.
     * (Why not just pass &i? Try it after it works!) */
    (void)results; (void)nthreads; (void)square_worker;
}

/* --- B: parallel_sum ---------------------------------------------------- */

struct sum_job {
    const int *arr;
    int start, end;  /* this thread handles arr[start .. end-1] */
    long partial;    /* this thread's answer */
};

static void *sum_worker(void *arg) {
    /* TODO: add up arr[start..end-1] into partial */
    (void)arg;
    return NULL;
}

long parallel_sum(const int *arr, int n, int nthreads) {
    /* TODO: slice i runs from i * n / nthreads to (i + 1) * n / nthreads.
     * Create the threads, join them all, add up the partial sums. */
    (void)arr; (void)n; (void)nthreads; (void)sum_worker;
    return 0;
}

/* --- C: parallel_square ------------------------------------------------- */

void parallel_square(int *arr, int n, int nthreads) {
    /* TODO: same slicing idea; each thread squares its own slice in place.
     * Write your own struct and worker function. */
    (void)arr; (void)n; (void)nthreads;
}
