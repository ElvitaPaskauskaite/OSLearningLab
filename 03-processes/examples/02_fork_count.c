/*
 * 02_fork_count.c
 * Shows: each fork doubles the number of processes. n forks in a row
 * give 2^n processes. Classic exam question!
 * Run:   make run EX=02_fork_count
 */
#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    fork();                 /* 1 process becomes 2 */
    fork();                 /* 2 processes become 4 */

    printf("hello from PID %d (parent %d)\n", (int)getpid(), (int)getppid());
    fflush(stdout);

    while (wait(NULL) > 0)  /* every process waits for its own children */
        ;
    return 0;
}
