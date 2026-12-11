/*
 * 04_producer_consumer.c
 * Shows: the BOUNDED BUFFER problem. A producer puts items into a buffer of
 * 5 slots; a consumer takes them out. The producer must wait when the buffer
 * is full, the consumer when it is empty, and they must never touch the
 * buffer at the same moment.
 *
 * This version uses a mutex + two CONDITION VARIABLES. Your exercise solves
 * it the textbook way, with three semaphores: empty, full and mutex.
 * Run:   make run EX=04_producer_consumer
 */
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>

#define SLOTS 5
#define ITEMS 12

int buffer[SLOTS];
int count = 0, in = 0, out = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;

void *producer(void *arg) {
    (void)arg;
    for (int item = 1; item <= ITEMS; item++) {
        pthread_mutex_lock(&mutex);
        while (count == SLOTS)                 /* full: sleep until a slot frees */
            pthread_cond_wait(&not_full, &mutex);
        buffer[in] = item;
        in = (in + 1) % SLOTS;
        count++;
        printf("produced %2d   [buffer holds %d]\n", item, count);
        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

void *consumer(void *arg) {
    (void)arg;
    for (int i = 0; i < ITEMS; i++) {
        pthread_mutex_lock(&mutex);
        while (count == 0)                     /* empty: sleep until an item arrives */
            pthread_cond_wait(&not_empty, &mutex);
        int item = buffer[out];
        out = (out + 1) % SLOTS;
        count--;
        printf("      consumed %2d   [buffer holds %d]\n", item, count);
        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&mutex);
        usleep(20 * 1000);                     /* slow consumer: buffer fills up */
    }
    return NULL;
}

int main(void) {
    pthread_t p, c;
    pthread_create(&p, NULL, producer, NULL);
    pthread_create(&c, NULL, consumer, NULL);
    pthread_join(p, NULL);
    pthread_join(c, NULL);
    puts("all items produced and consumed, in order");
    return 0;
}
