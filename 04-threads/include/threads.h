#ifndef THREADS_H
#define THREADS_H

#define MAX_THREADS 16

/* Start nthreads threads (1..MAX_THREADS). Thread number k (0, 1, 2 ...)
 * must store k * k into results[k]. Wait for all of them before returning.
 * Watch out: every thread needs ITS OWN k. Passing &i from a loop gives
 * them all the same, changing variable! */
void fill_squares(int *results, int nthreads);

/* Add up arr[0..n-1] using nthreads threads (1..MAX_THREADS). Split the
 * array into nthreads roughly equal slices; each thread sums its slice into
 * its own struct, then the main thread joins them and adds the partial sums.
 * No locks needed: no two threads write the same memory. */
long parallel_sum(const int *arr, int n, int nthreads);

/* Square every element of arr in place using nthreads threads, each
 * working on its own slice. */
void parallel_square(int *arr, int n, int nthreads);

#endif
