/*
 * 05_sum_to_n.c
 * Shows: a complete small thread program in the style exam questions use.
 * Read it, predict the output for each command below, then run them.
 * Run:   make run EX=05_sum_to_n ARGS=10
 *        make run EX=05_sum_to_n
 *        make run EX=05_sum_to_n ARGS="10 20"
 */
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

long total;                            /* the thread stores its answer here */
void *summer(void *param);             /* the thread function */

int main(int argc, char *argv[]) {
    pthread_t tid;

    if (argc != 2) {
        fprintf(stderr, "usage: %s <n>\n", argv[0]);
        return 1;
    }

    if (pthread_create(&tid, NULL, summer, argv[1]) != 0) {
        fprintf(stderr, "unable to create thread\n");
        return 1;
    }
    pthread_join(tid, NULL);
    printf("sum of 1..%s = %ld\n", argv[1], total);
    return 0;
}

void *summer(void *param) {
    int n = atoi(param);               /* param is argv[1], a string */
    total = 0;
    for (int i = 1; i <= n; i++) total += i;
    return NULL;
}
