/*
 * Chapter 04 worked solutions.
 */
#include <pthread.h>
#include "threads.h"

/* --- A: fill_squares ---------------------------------------------------- */

struct square_job {
    int  k;
    int *results;
};

static void *square_worker(void *arg) {
    struct square_job *job = arg;
    job->results[job->k] = job->k * job->k;
    return NULL;
}

void fill_squares(int *results, int nthreads) {
    pthread_t tids[MAX_THREADS];
    struct square_job jobs[MAX_THREADS];   /* one per thread: never shared */

    for (int i = 0; i < nthreads; i++) {
        jobs[i].k = i;
        jobs[i].results = results;
        pthread_create(&tids[i], NULL, square_worker, &jobs[i]);
    }
    for (int i = 0; i < nthreads; i++)
        pthread_join(tids[i], NULL);
}

/* --- B: parallel_sum ---------------------------------------------------- */

struct sum_job {
    const int *arr;
    int start, end;
    long partial;
};

static void *sum_worker(void *arg) {
    struct sum_job *job = arg;
    job->partial = 0;
    for (int i = job->start; i < job->end; i++)
        job->partial += job->arr[i];
    return NULL;
}

long parallel_sum(const int *arr, int n, int nthreads) {
    pthread_t tids[MAX_THREADS];
    struct sum_job jobs[MAX_THREADS];

    for (int i = 0; i < nthreads; i++) {
        jobs[i].arr = arr;
        jobs[i].start = (int)((long)i * n / nthreads);
        jobs[i].end = (int)((long)(i + 1) * n / nthreads);
        pthread_create(&tids[i], NULL, sum_worker, &jobs[i]);
    }

    long total = 0;
    for (int i = 0; i < nthreads; i++) {
        pthread_join(tids[i], NULL);       /* partial is ready after join */
        total += jobs[i].partial;
    }
    return total;
}

/* --- C: parallel_square ------------------------------------------------- */

struct square_slice {
    int *arr;
    int start, end;
};

static void *square_slice_worker(void *arg) {
    struct square_slice *s = arg;
    for (int i = s->start; i < s->end; i++)
        s->arr[i] = s->arr[i] * s->arr[i];
    return NULL;
}

void parallel_square(int *arr, int n, int nthreads) {
    pthread_t tids[MAX_THREADS];
    struct square_slice slices[MAX_THREADS];

    for (int i = 0; i < nthreads; i++) {
        slices[i].arr = arr;
        slices[i].start = (int)((long)i * n / nthreads);
        slices[i].end = (int)((long)(i + 1) * n / nthreads);
        pthread_create(&tids[i], NULL, square_slice_worker, &slices[i]);
    }
    for (int i = 0; i < nthreads; i++)
        pthread_join(tids[i], NULL);
}
