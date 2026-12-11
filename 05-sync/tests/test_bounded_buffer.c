#include "minitest.h"
#include "bounded_buffer.h"
#include <signal.h>
#include <unistd.h>
static void timed_out(int sig) {
    (void)sig;
    const char msg[] = "[FAIL] timed out after 10 s: a thread is stuck (deadlock? missing post/unlock?)\n";
    write(STDOUT_FILENO, msg, sizeof msg - 1);
    _exit(1);
}
#define START_WATCHDOG() (signal(SIGALRM, timed_out), alarm(10))

#define PER 2000
static struct bounded_buffer bb;
static long consumed_sum[2];

static void *producer(void *arg) {
    (void)arg;
    for (int i = 1; i <= PER; i++) bb_put(&bb, i);
    return NULL;
}

static void *consumer(void *arg) {
    long *sum = arg;
    for (int i = 0; i < PER; i++) *sum += bb_get(&bb);
    return NULL;
}

int main(void) {
    START_WATCHDOG();

    bb_init(&bb, 3);
    bb_put(&bb, 10); bb_put(&bb, 20); bb_put(&bb, 30);
    CHECK_INT(bb_get(&bb), 10, "first in, first out: read from items[out]");
    CHECK_INT(bb_get(&bb), 20, "out must advance after each get");
    bb_put(&bb, 40);
    CHECK_INT(bb_get(&bb), 30, "in and out wrap around with % capacity");
    CHECK_INT(bb_get(&bb), 40, "in and out wrap around with % capacity");
    bb_destroy(&bb);

    bb_init(&bb, 5);
    pthread_t p[2], c[2];
    for (int i = 0; i < 2; i++) {
        pthread_create(&p[i], NULL, producer, NULL);
        pthread_create(&c[i], NULL, consumer, &consumed_sum[i]);
    }
    for (int i = 0; i < 2; i++) { pthread_join(p[i], NULL); pthread_join(c[i], NULL); }
    CHECK_INT(consumed_sum[0] + consumed_sum[1], 2L * PER * (PER + 1) / 2,
              "every item produced must be consumed exactly once");
    CHECK_INT(bb.empty.value, 5, "at the end all 5 slots are free again");
    CHECK_INT(bb.full.value, 0, "and no slots are full");
    bb_destroy(&bb);

    return MT_SUMMARY("05 bounded buffer");
}
