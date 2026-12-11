/*
 * 03_exec_wait.c
 * Shows: fork + exec + wait, the way every shell runs a command.
 * exec REPLACES the child's program with a new one; it never returns
 * unless it fails.
 * Run:   make run EX=03_exec_wait
 *        make run EX=03_exec_wait ARGS="echo hello from exec"
 */
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>

int main(int argc, char *argv[]) {
    char *default_cmd[] = {"ls", "-l", NULL};
    char **cmd = (argc > 1) ? &argv[1] : default_cmd;

    pid_t pid = fork();
    if (pid < 0) { perror("fork"); return 1; }

    if (pid == 0) {
        printf("child %d: about to exec \"%s\"\n", (int)getpid(), cmd[0]);
        fflush(stdout);
        execvp(cmd[0], cmd);            /* searches PATH for the program */
        perror("execvp");               /* only reached if exec failed */
        _exit(127);
    }

    int status;
    waitpid(pid, &status, 0);
    if (WIFEXITED(status))
        printf("parent: child %d finished with exit status %d\n",
               (int)pid, WEXITSTATUS(status));
    return 0;
}
