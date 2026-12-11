/*
 * 05_mini_shell.c
 * Shows: a working mini shell in ~120 lines. It reads a line, splits it into
 * words, and runs it with fork + execvp + waitpid. Supports:
 *   built-ins:   cd DIR, exit
 *   background:  sleep 5 &
 *   one pipe:    ls -l | wc -l
 * Run:   ./build/05_mini_shell        (type exit or press Ctrl-D to quit)
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_LINE 1024
#define MAX_ARGS 64

static int split(char *line, char **argv) {
    int argc = 0;
    for (char *w = strtok(line, " \t\n"); w != NULL && argc < MAX_ARGS - 1;
         w = strtok(NULL, " \t\n"))
        argv[argc++] = w;
    argv[argc] = NULL;
    return argc;
}

static void run_pipeline(char **left, char **right) {
    int fd[2];                       /* fd[0] = read end, fd[1] = write end */
    if (pipe(fd) < 0) { perror("pipe"); return; }

    pid_t a = fork();
    if (a == 0) {                    /* left command writes into the pipe */
        dup2(fd[1], STDOUT_FILENO);
        close(fd[0]); close(fd[1]);
        execvp(left[0], left);
        perror(left[0]); _exit(127);
    }
    pid_t b = fork();
    if (b == 0) {                    /* right command reads from the pipe */
        dup2(fd[0], STDIN_FILENO);
        close(fd[0]); close(fd[1]);
        execvp(right[0], right);
        perror(right[0]); _exit(127);
    }
    close(fd[0]); close(fd[1]);      /* parent must close both ends */
    waitpid(a, NULL, 0);
    waitpid(b, NULL, 0);
}

int main(void) {
    char line[MAX_LINE];
    char *argv[MAX_ARGS];
    int interactive = isatty(STDIN_FILENO);

    while (1) {
        /* reap finished background jobs without blocking */
        pid_t done;
        while ((done = waitpid(-1, NULL, WNOHANG)) > 0)
            printf("[background job %d finished]\n", (int)done);

        if (interactive) { printf("os2sh> "); fflush(stdout); }
        if (fgets(line, sizeof line, stdin) == NULL) break;   /* Ctrl-D */

        int argc = split(line, argv);
        if (argc == 0) continue;

        if (strcmp(argv[0], "exit") == 0) break;
        if (strcmp(argv[0], "cd") == 0) {        /* must run in the shell itself */
            if (chdir(argc > 1 ? argv[1] : getenv("HOME")) < 0) perror("cd");
            continue;
        }

        /* look for a pipe symbol */
        int bar = -1;
        for (int i = 0; i < argc; i++) if (strcmp(argv[i], "|") == 0) bar = i;
        if (bar > 0 && bar < argc - 1) {
            argv[bar] = NULL;
            run_pipeline(argv, &argv[bar + 1]);
            continue;
        }

        int background = (strcmp(argv[argc - 1], "&") == 0);
        if (background) argv[--argc] = NULL;
        if (argc == 0) continue;

        pid_t pid = fork();
        if (pid < 0) { perror("fork"); continue; }
        if (pid == 0) {
            execvp(argv[0], argv);
            perror(argv[0]);
            _exit(127);
        }
        if (background) printf("[started %d in background]\n", (int)pid);
        else waitpid(pid, NULL, 0);
    }
    if (interactive) printf("bye\n");
    return 0;
}
