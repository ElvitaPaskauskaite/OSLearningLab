#include "minitest.h"
#include "counter.h"
#include <signal.h>
#include <unistd.h>
static void timed_out(int sig) {
    (void)sig;
    const char msg[] = "[FAIL] timed out after 10 s: a thread is stuck (deadlock? missing post/unlock?)\n";
    write(STDOUT_FILENO, msg, sizeof msg - 1);
    _exit(1);
}
#define START_WATCHDOG() (signal(SIGALRM, timed_out), alarm(10))

int main(void) {
    START_WATCHDOG();
    CHECK_INT(locked_count(1, 1000), 1000, "1 thread: create, join, return counter");
    CHECK_INT(locked_count(4, 200000), 800000,
              "4 threads: lock around counter++ or updates get lost");
    CHECK_INT(locked_count(8, 50000), 400000, "8 threads");
    return MT_SUMMARY("05 locked counter");
}
