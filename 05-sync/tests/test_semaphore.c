#include <stdatomic.h>
#include "minitest.h"
#include "semaphore.h"
#include <signal.h>
#include <unistd.h>
static void timed_out(int sig) {
    (void)sig;
    const char msg[] = "[FAIL] timed out after 10 s: a thread is stuck (deadlock? missing post/unlock?)\n";
    write(STDOUT_FILENO, msg, sizeof msg - 1);
    _exit(1);
}
#define START_WATCHDOG() (signal(SIGALRM, timed_out), alarm(10))

static my_sem s;
static atomic_int passed = 0;
static atomic_int active = 0, max_active = 0;

static void *waiter(void *arg) {
    (void)arg;
    my_sem_wait(&s);
    passed = 1;
    return NULL;
}

static void *limited(void *arg) {
    (void)arg;
    my_sem_wait(&s);
    int now = ++active;
    int seen = max_active;
    while (now > seen && !atomic_compare_exchange_weak(&max_active, &seen, now))
        ;
    usleep(20 * 1000);
    --active;
    my_sem_post(&s);
    return NULL;
}

int main(void) {
    START_WATCHDOG();

    my_sem_init(&s, 0);
    pthread_t t;
    pthread_create(&t, NULL, waiter, NULL);
    usleep(100 * 1000);
    CHECK(passed == 0, "wait() on a semaphore with value 0 must BLOCK");
    my_sem_post(&s);
    pthread_join(t, NULL);
    CHECK(passed == 1, "post() must wake the waiting thread");
    my_sem_destroy(&s);

    my_sem_init(&s, 2);
    pthread_t ts[6];
    for (int i = 0; i < 6; i++) pthread_create(&ts[i], NULL, limited, NULL);
    for (int i = 0; i < 6; i++) pthread_join(ts[i], NULL);
    CHECK(max_active <= 2, "a semaphore of 2 lets at most 2 threads in at once");
    CHECK(max_active == 2, "and it should let 2 in (not just 1)");
    CHECK_INT(s.value, 2, "after everyone posts, value is back to 2");
    my_sem_destroy(&s);

    return MT_SUMMARY("05 semaphore");
}
