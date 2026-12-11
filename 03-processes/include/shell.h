#ifndef SHELL_H
#define SHELL_H

/* Split line into words separated by spaces, tabs or newlines.
 * Store pointers to the words in argv (modifying line in place, as strtok
 * does), put NULL after the last word, and return the number of words.
 * argv has room for max_args pointers INCLUDING the final NULL, so at most
 * max_args - 1 words are stored. */
int parse_line(char *line, char **argv, int max_args);

/* If the last word is "&", remove it (set it to NULL, decrease *argc) and
 * return 1, meaning "run in the background". Otherwise return 0. */
int strip_background(char **argv, int *argc);

/* Run argv[0] with arguments argv as a CHILD process and wait for it:
 *   fork() -> child: execvp(argv[0], argv); if exec fails, _exit(127)
 *          -> parent: waitpid(child, &status, 0)
 * Return the child's exit status (WEXITSTATUS), 127 if the program could
 * not be run, or -1 if fork itself failed. */
int run_command(char **argv);

#endif
