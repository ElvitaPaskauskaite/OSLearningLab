/*
 * 02_mutex_fix.c
 * Shows: fixing the race with a MUTEX (mutual exclusion lock). Only one
 * thread can hold the lock, so only one can be in the critical section.
 * A thread that finds it locked is BLOCKED (put to sleep), not spinning.
 * Run:   make run EX=02_mutex_fix
 */
#include <stdio.h>
#include <pthread.h>

#define TIMES 1000000

long counter = 0;
pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;

void *adder(void *arg) {
    (void)arg;
    for (int i = 0; i < TIMES; i++) {
        pthread_mutex_lock(&lock);     /* entry section    */
        counter++;                     /* critical section */
        pthread_mutex_unlock(&lock);   /* exit section     */
    }
    return NULL;
}

int main(void) {
    pthread_t a, b;
    pthread_create(&a, NULL, adder, NULL);
    pthread_create(&b, NULL, adder, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("expected %d, got %ld\n", 2 * TIMES, counter);
    return 0;
}
