/*
 * 04_threads_vs_processes.c
 * Shows: threads in one process SHARE global data and the heap, but each
 * has its OWN stack (local variables). A forked child gets a COPY of
 * everything instead.
 * Run:   make run EX=04_threads_vs_processes
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <sys/wait.h>

int counter = 0;                       /* one global variable */

void *bump(void *arg) {
    int id = *(int *)arg;
    counter += 10;                     /* the SAME global for every thread */
    printf("  thread %d: counter is now %d\n", id, counter);
    return NULL;
}

void *show_stack(void *arg) {
    int local = *(int *)arg;           /* lives on THIS thread's own stack */
    printf("  thread %d: my local variable is at %p\n", local, (void *)&local);
    usleep(100 * 1000);                /* stay alive so both stacks exist at once */
    return NULL;
}

int main(void) {
    printf("THREADS (shared global):\n");
    pthread_t t1, t2;
    int id1 = 1, id2 = 2;
    pthread_create(&t1, NULL, bump, &id1);
    pthread_join(t1, NULL);            /* joined one at a time: no race */
    pthread_create(&t2, NULL, bump, &id2);
    pthread_join(t2, NULL);
    printf("  main sees counter = %d\n\n", counter);

    printf("THREADS (separate stacks, both running at once):\n");
    pthread_create(&t1, NULL, show_stack, &id1);
    pthread_create(&t2, NULL, show_stack, &id2);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    printf("\n");

    printf("PROCESS (copied global):\n");
    fflush(stdout);
    pid_t pid = fork();
    if (pid == 0) {
        counter += 1000;
        printf("  child: counter = %d\n", counter);
        exit(0);
    }
    waitpid(pid, NULL, 0);
    printf("  parent still sees counter = %d\n", counter);
    return 0;
}
