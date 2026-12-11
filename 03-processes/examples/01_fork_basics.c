/*
 * 01_fork_basics.c
 * Shows: fork() makes a copy of the running process. It returns TWICE:
 * 0 in the child, and the child's PID in the parent.
 * Run:   make run EX=01_fork_basics
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    int x = 100;
    printf("before fork: I am PID %d\n", (int)getpid());
    fflush(stdout);   /* empty the output buffer so it isn't copied too */

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
        exit(1);
    } else if (pid == 0) {
        /* CHILD: its own copy of x */
        x = x + 1;
        printf("child:  fork returned 0.   My PID %d, parent %d, x = %d\n",
               (int)getpid(), (int)getppid(), x);
        exit(7);      /* the parent can read this exit status */
    } else {
        /* PARENT */
        int status;
        waitpid(pid, &status, 0);   /* block until the child finishes */
        printf("parent: fork returned %d. My PID %d, x = %d (unchanged)\n",
               (int)pid, (int)getpid(), x);
        if (WIFEXITED(status))
            printf("parent: child exited with status %d\n", WEXITSTATUS(status));
    }
    return 0;
}
