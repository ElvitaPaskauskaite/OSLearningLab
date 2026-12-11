/*
 * Chapter 05 exercise C: the bounded buffer with SEMAPHORES (your my_sem).
 * Test with: make check   (needs exercise B to work first!)
 * The algorithm is at the top of include/bounded_buffer.h.
 */
#include <pthread.h>
#include "bounded_buffer.h"

void bb_init(struct bounded_buffer *b, int capacity) {
    /* TODO: capacity, in = out = 0;
     * my_sem_init(&b->empty, capacity); my_sem_init(&b->full, 0);
     * pthread_mutex_init(&b->mutex, NULL); */
    (void)b; (void)capacity;
}

void bb_put(struct bounded_buffer *b, int item) {
    /* TODO: wait(empty); lock; items[in] = item; in = (in + 1) % capacity;
     * unlock; post(full). */
    (void)b; (void)item;
}

int bb_get(struct bounded_buffer *b) {
    /* TODO: wait(full); lock; item = items[out]; out = (out + 1) % capacity;
     * unlock; post(empty); return item. */
    (void)b;
    return 0;
}

void bb_destroy(struct bounded_buffer *b) {
    /* TODO: destroy both semaphores and the mutex */
    (void)b;
}
