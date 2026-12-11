#include <string.h>
#include "minitest.h"
#include "shell.h"

int main(void) {
    char *argv[8];
#define RESET() memset(argv, 0, sizeof argv)
    RESET();

    char l1[] = "  ls   -l\t/tmp \n";
    CHECK_INT(parse_line(l1, argv, 8), 3, "split on spaces, tabs and newlines");
    CHECK(argv[0] && strcmp(argv[0], "ls") == 0, "argv[0] is the program name");
    CHECK(argv[2] && strcmp(argv[2], "/tmp") == 0, "the newline must not stay in the last word");
    CHECK(argv[3] == NULL, "argv must end with NULL for execvp");

    RESET();
    char l2[] = "   \n";
    CHECK_INT(parse_line(l2, argv, 8), 0, "a blank line has 0 words");
    CHECK(argv[0] == NULL, "even with 0 words, argv[0] = NULL");

    RESET();
    char l3[] = "a b c d e f g h i j";
    CHECK_INT(parse_line(l3, argv, 4), 3, "store at most max_args - 1 words");
    CHECK(argv[3] == NULL, "leave room for the final NULL");

    RESET();
    char l4[] = "sleep 5 &";
    int argc = parse_line(l4, argv, 8);
    CHECK_INT(strip_background(argv, &argc), 1, "a final & means background");
    CHECK_INT(argc, 2, "& is removed from the count");
    CHECK(argv[2] == NULL, "& is replaced by NULL");
    RESET();
    char l5[] = "echo hi";
    argc = parse_line(l5, argv, 8);
    CHECK_INT(strip_background(argv, &argc), 0, "no & means foreground");

    char *t[] = {"true", NULL};
    char *f[] = {"false", NULL};
    char *three[] = {"sh", "-c", "exit 3", NULL};
    char *missing[] = {"no-such-program-os2", NULL};
    CHECK_INT(run_command(t), 0, "'true' exits with status 0: return WEXITSTATUS");
    CHECK_INT(run_command(f), 1, "'false' exits with status 1");
    CHECK_INT(run_command(three), 3, "pass the whole argv to execvp");
    CHECK_INT(run_command(missing), 127, "if execvp fails, the child must _exit(127)");

    return MT_SUMMARY("03 shell");
}
