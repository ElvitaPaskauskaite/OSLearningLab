/*
 * 02_join_or_not.c
 * Shows: what happens if main does NOT join. When main returns, the whole
 * process ends, taking every thread with it, finished or not.
 * Run:   make run EX=02_join_or_not             (no join: thread is cut off)
 *        make run EX=02_join_or_not ARGS=join   (join: thread finishes)
 */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

int result = 0;                        /* global: shared by all threads */

void *slow_worker(void *arg) {
    (void)arg;
    usleep(200 * 1000);                /* pretend to work for 0.2 s */
    result = 42;
    printf("  worker: finished, result = 42\n");
    return NULL;
}

int main(int argc, char *argv[]) {
    int do_join = (argc > 1 && strcmp(argv[1], "join") == 0);
    pthread_t tid;
    pthread_create(&tid, NULL, slow_worker, NULL);

    if (do_join) pthread_join(tid, NULL);

    printf("main: result = %d (%s)\n", result,
           do_join ? "joined, so the worker finished first"
                   : "no join, so main did not wait");
    return 0;                          /* the process ends here */
}
