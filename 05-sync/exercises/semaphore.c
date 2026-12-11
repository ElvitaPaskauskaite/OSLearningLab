/*
 * Chapter 05 exercise B: build a counting semaphore from a mutex and a
 * condition variable.   Test with: make check
 *
 * Remember:
 *   pthread_cond_wait(&cond, &lock) - must be called while holding lock;
 *       it unlocks, sleeps until signalled, then re-locks before returning.
 *   Always re-check the condition in a WHILE loop (wake-ups can be spurious).
 */
#include <pthread.h>
#include "semaphore.h"

void my_sem_init(my_sem *s, int value) {
    /* TODO: set value; pthread_mutex_init(&s->lock, NULL);
     * pthread_cond_init(&s->cond, NULL); */
    (void)s; (void)value;
}

void my_sem_wait(my_sem *s) {
    /* TODO: lock; while (value == 0) cond_wait; value--; unlock */
    (void)s;
}

void my_sem_post(my_sem *s) {
    /* TODO: lock; value++; cond_signal (wake one waiter); unlock */
    (void)s;
}

void my_sem_destroy(my_sem *s) {
    /* TODO: destroy the mutex and the condition variable */
    (void)s;
}
