/*
 * Chapter 03 worked solution: the core of a shell.
 */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "shell.h"

int parse_line(char *line, char **argv, int max_args) {
    int argc = 0;
    char *word = strtok(line, " \t\n");
    while (word != NULL && argc < max_args - 1) {
        argv[argc++] = word;
        word = strtok(NULL, " \t\n");
    }
    argv[argc] = NULL;   /* execvp needs a NULL-terminated list */
    return argc;
}

int strip_background(char **argv, int *argc) {
    if (*argc > 0 && strcmp(argv[*argc - 1], "&") == 0) {
        (*argc)--;
        argv[*argc] = NULL;
        return 1;
    }
    return 0;
}

int run_command(char **argv) {
    pid_t pid = fork();
    if (pid < 0) return -1;

    if (pid == 0) {                 /* child */
        execvp(argv[0], argv);      /* only returns if it failed */
        _exit(127);                 /* _exit: don't flush the parent's buffers */
    }

    int status;                     /* parent */
    if (waitpid(pid, &status, 0) < 0) return -1;
    if (WIFEXITED(status)) return WEXITSTATUS(status);
    return -1;                      /* killed by a signal */
}
