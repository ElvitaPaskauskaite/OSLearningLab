#ifndef BOUNDED_BUFFER_H
#define BOUNDED_BUFFER_H

#include <pthread.h>
#include "semaphore.h"

#define BB_MAX 64

/* The bounded buffer (producer-consumer) problem, solved with semaphores:
 *   empty = capacity  (free slots)     full = 0 (filled slots)
 *   mutex             (one thread touches items/in/out at a time)
 *
 *   producer:  wait(empty); lock(mutex); add item;    unlock(mutex); post(full)
 *   consumer:  wait(full);  lock(mutex); remove item; unlock(mutex); post(empty)
 */
struct bounded_buffer {
    int items[BB_MAX];
    int capacity;           /* 1..BB_MAX                           */
    int in;                 /* next slot to write (wraps around)   */
    int out;                /* next slot to read  (wraps around)   */
    my_sem empty, full;
    pthread_mutex_t mutex;
};

void bb_init(struct bounded_buffer *b, int capacity);
void bb_put(struct bounded_buffer *b, int item);   /* blocks while full  */
int  bb_get(struct bounded_buffer *b);             /* blocks while empty */
void bb_destroy(struct bounded_buffer *b);

#endif
