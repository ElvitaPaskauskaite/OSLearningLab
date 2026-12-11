/*
 * 03_args_and_results.c
 * Shows: passing several values INTO a thread (pack them in a struct) and
 * getting a result OUT (store it in the same struct). Also: why each
 * thread needs its own struct.
 * Run:   make run EX=03_args_and_results
 */
#include <stdio.h>
#include <pthread.h>

struct job {
    int  from, to;      /* input:  the range to add up    */
    long sum;           /* output: written by the thread  */
};

void *add_range(void *arg) {
    struct job *j = arg;
    j->sum = 0;
    for (int i = j->from; i <= j->to; i++) j->sum += i;
    return NULL;
}

int main(void) {
    pthread_t tids[3];
    struct job jobs[3] = { {1, 100, 0}, {101, 200, 0}, {201, 300, 0} };

    for (int i = 0; i < 3; i++)
        pthread_create(&tids[i], NULL, add_range, &jobs[i]);   /* own struct each */

    long total = 0;
    for (int i = 0; i < 3; i++) {
        pthread_join(tids[i], NULL);
        printf("thread %d summed %d..%d = %ld\n", i, jobs[i].from, jobs[i].to, jobs[i].sum);
        total += jobs[i].sum;
    }
    printf("total 1..300 = %ld (check: 300*301/2 = %d)\n", total, 300 * 301 / 2);
    return 0;
}
