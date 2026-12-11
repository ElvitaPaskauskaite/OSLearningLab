/*
 * 05_deadlock.c
 * Shows: a DEADLOCK. Thread 1 locks A then wants B; thread 2 locks B then
 * wants A. Each holds what the other needs, so both wait forever.
 * All four conditions hold: mutual exclusion, hold and wait,
 * no preemption, circular wait.
 * The fix: always lock in the SAME ORDER, which breaks circular wait.
 * Run:   make run EX=05_deadlock                 (deadlocks; alarm ends it)
 *        make run EX=05_deadlock ARGS=ordered    (fixed)
 */
#include <stdio.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <pthread.h>

pthread_mutex_t A = PTHREAD_MUTEX_INITIALIZER;
pthread_mutex_t B = PTHREAD_MUTEX_INITIALIZER;
int ordered = 0;

void on_alarm(int sig) {
    (void)sig;
    const char msg[] = "\nDEADLOCK: both threads stuck for 2 seconds - giving up.\n";
    write(STDOUT_FILENO, msg, sizeof msg - 1);
    _exit(1);
}

void *thread1(void *arg) {
    (void)arg;
    pthread_mutex_lock(&A);   printf("thread 1: locked A, wants B\n");
    usleep(100 * 1000);       /* give thread 2 time to grab B */
    pthread_mutex_lock(&B);   printf("thread 1: locked B - working\n");
    pthread_mutex_unlock(&B);
    pthread_mutex_unlock(&A);
    return NULL;
}

void *thread2(void *arg) {
    (void)arg;
    pthread_mutex_t *first = ordered ? &A : &B;    /* the fix: same order */
    pthread_mutex_t *second = ordered ? &B : &A;
    pthread_mutex_lock(first);
    printf("thread 2: locked %s, wants %s\n", ordered ? "A" : "B", ordered ? "B" : "A");
    usleep(100 * 1000);
    pthread_mutex_lock(second);
    printf("thread 2: locked %s - working\n", ordered ? "B" : "A");
    pthread_mutex_unlock(second);
    pthread_mutex_unlock(first);
    return NULL;
}

int main(int argc, char *argv[]) {
    setvbuf(stdout, NULL, _IONBF, 0);   /* print immediately, even when piped */
    ordered = (argc > 1 && strcmp(argv[1], "ordered") == 0);
    signal(SIGALRM, on_alarm);
    alarm(2);                                       /* watchdog */

    pthread_t t1, t2;
    pthread_create(&t1, NULL, thread1, NULL);
    pthread_create(&t2, NULL, thread2, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    puts("both threads finished: no deadlock");
    return 0;
}
