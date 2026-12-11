/*
 * Chapter 05 worked solution B: a counting semaphore.
 */
#include <pthread.h>
#include "semaphore.h"

void my_sem_init(my_sem *s, int value) {
    s->value = value;
    pthread_mutex_init(&s->lock, NULL);
    pthread_cond_init(&s->cond, NULL);
}

void my_sem_wait(my_sem *s) {
    pthread_mutex_lock(&s->lock);
    while (s->value == 0)                    /* no permits: sleep */
        pthread_cond_wait(&s->cond, &s->lock);
    s->value--;                              /* take a permit */
    pthread_mutex_unlock(&s->lock);
}

void my_sem_post(my_sem *s) {
    pthread_mutex_lock(&s->lock);
    s->value++;                              /* give a permit back */
    pthread_cond_signal(&s->cond);           /* wake one sleeper, if any */
    pthread_mutex_unlock(&s->lock);
}

void my_sem_destroy(my_sem *s) {
    pthread_mutex_destroy(&s->lock);
    pthread_cond_destroy(&s->cond);
}
