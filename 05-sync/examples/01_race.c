/*
 * 01_race.c
 * Shows: a RACE CONDITION. Two threads each add 1 to a shared counter
 * 1,000,000 times. The answer should be 2,000,000 but usually isn't.
 *
 * Why: counter++ is really three machine steps:
 *     LOAD  register <- counter
 *     ADD   register <- register + 1
 *     STORE counter  <- register
 * If thread A is interrupted after LOAD, thread B can update counter, and
 * then A STOREs its old value + 1, so B's update is lost.
 *
 * Run:   make run EX=01_race       (run it several times)
 */
#include <stdio.h>
#include <pthread.h>

#define TIMES 1000000

volatile long counter = 0;   /* volatile: stop the compiler hiding the race */

void *adder(void *arg) {
    (void)arg;
    for (int i = 0; i < TIMES; i++)
        counter++;           /* the CRITICAL SECTION, unprotected */
    return NULL;
}

int main(void) {
    pthread_t a, b;
    pthread_create(&a, NULL, adder, NULL);
    pthread_create(&b, NULL, adder, NULL);
    pthread_join(a, NULL);
    pthread_join(b, NULL);

    printf("expected %d, got %ld", 2 * TIMES, counter);
    printf("%s\n", counter == 2 * TIMES ? "  (lucky this time - run it again)"
                                        : "  <- updates were LOST");
    return 0;
}
