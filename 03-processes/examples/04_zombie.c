/*
 * 04_zombie.c
 * Shows: a ZOMBIE is a child that has finished but whose parent has not
 * called wait() yet. Its entry stays in the process table (state Z) so the
 * parent can still collect its exit status.
 * Run:   make run EX=04_zombie
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(void) {
    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        exit(0);                        /* child finishes immediately */
    }

    sleep(1);                           /* parent is busy, NOT waiting */
    char cmd[64];
    snprintf(cmd, sizeof cmd, "ps -o pid,ppid,stat,comm -p %d", (int)pid);
    printf("child %d has exited but nobody waited for it. STAT Z = zombie:\n", (int)pid);
    fflush(stdout);
    system(cmd);

    waitpid(pid, NULL, 0);              /* "reap" the zombie */
    printf("\nafter waitpid, the zombie is gone:\n");
    fflush(stdout);
    system(cmd);
    return 0;
}
