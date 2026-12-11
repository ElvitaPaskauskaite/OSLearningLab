/*
 * Chapter 03 exercise: the core of a shell.   Test with: make check
 * Contracts are in include/shell.h. examples/05_mini_shell.c shows a full
 * shell, so try to write these yourself before peeking at it.
 */
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include "shell.h"

int parse_line(char *line, char **argv, int max_args) {
    /* TODO: use strtok(line, " \t\n") then strtok(NULL, " \t\n") in a loop.
     * Stop when there are no more words or you have max_args - 1 of them.
     * Finish with argv[argc] = NULL and return argc. */
    (void)line; (void)max_args;
    argv[0] = NULL;
    return 0;
}

int strip_background(char **argv, int *argc) {
    /* TODO: if *argc > 0 and argv[*argc - 1] is "&" (use strcmp),
     * remove it and return 1. Otherwise return 0. */
    (void)argv; (void)argc;
    return 0;
}

int run_command(char **argv) {
    /* TODO:
     *   pid_t pid = fork();
     *   if fork failed: return -1
     *   CHILD  (pid == 0): execvp(argv[0], argv); then _exit(127)
     *   PARENT: waitpid(pid, &status, 0);
     *           if WIFEXITED(status) return WEXITSTATUS(status) */
    (void)argv;
    return -1;
}
