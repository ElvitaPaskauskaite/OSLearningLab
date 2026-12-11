/*
 * 03_test_and_set.c
 * Shows: a SPINLOCK built on the hardware TEST-AND-SET instruction.
 * test_and_set ATOMICALLY (in one uninterruptible step) sets a flag to true
 * and returns its OLD value:
 *     old false -> we got the lock
 *     old true  -> someone else has it, so try again (BUSY WAITING)
 * Compare with wait/signal (semaphores), where a waiting thread sleeps
 * instead of burning CPU time.
 * Run:   make run EX=03_test_and_set
 */
#include <stdio.h>
#include <stdatomic.h>
#include <pthread.h>

#define TIMES 1000000

long counter = 0;
atomic_flag lock = ATOMIC_FLAG_INIT;
long spins = 0;                         /* total retries, added up at the end */

/* returns how many times this call had to retry */
long acquire(void) {
    long tries = 0;
    while (atomic_flag_test_and_set(&lock))   /* returns the OLD value */
        tries++;                               /* spin, spin, spin...  */
    return tries;
}

void release(void) {
    atomic_flag_clear(&lock);
}

void *adder(void *arg) {
    (void)arg;
    long my_spins = 0;
    for (int i = 0; i < TIMES; i++) {
        my_spins += acquire();
        counter++;
        release();
    }
    acquire();                          /* spins is shared too: protect it */
    spins += my_spins;
    release();
    return NULL;
}

int main(void) {
    pthread_t a, b;
    pthread_create(&a, NULL, adder, NULL);
    pthread_create(&b, NULL, adder, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);
    printf("expected %d, got %ld\n", 2 * TIMES, counter);
    printf("threads busy-waited roughly %ld times\n", spins);
    return 0;
}
