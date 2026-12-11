/*
 * Chapter 05 worked solution C: bounded buffer with semaphores.
 */
#include <pthread.h>
#include "bounded_buffer.h"

void bb_init(struct bounded_buffer *b, int capacity) {
    b->capacity = capacity;
    b->in = 0;
    b->out = 0;
    my_sem_init(&b->empty, capacity);   /* all slots free */
    my_sem_init(&b->full, 0);           /* nothing to consume yet */
    pthread_mutex_init(&b->mutex, NULL);
}

void bb_put(struct bounded_buffer *b, int item) {
    my_sem_wait(&b->empty);             /* 1. wait for a free slot   */
    pthread_mutex_lock(&b->mutex);      /* 2. then lock the buffer   */
    b->items[b->in] = item;
    b->in = (b->in + 1) % b->capacity;
    pthread_mutex_unlock(&b->mutex);
    my_sem_post(&b->full);              /* 3. one more full slot     */
}

int bb_get(struct bounded_buffer *b) {
    my_sem_wait(&b->full);              /* wait for an item          */
    pthread_mutex_lock(&b->mutex);
    int item = b->items[b->out];
    b->out = (b->out + 1) % b->capacity;
    pthread_mutex_unlock(&b->mutex);
    my_sem_post(&b->empty);             /* one more free slot        */
    return item;
}

void bb_destroy(struct bounded_buffer *b) {
    my_sem_destroy(&b->empty);
    my_sem_destroy(&b->full);
    pthread_mutex_destroy(&b->mutex);
}
