/*
 * 01_create_join.c
 * Shows: the four arguments of pthread_create, and pthread_join.
 *
 *   int pthread_create(pthread_t *tid,              1. where to store the new thread's ID
 *                      const pthread_attr_t *attr,  2. attributes (NULL = defaults)
 *                      void *(*start)(void *),      3. the function the thread runs
 *                      void *arg);                  4. ONE pointer passed to that function
 *
 * Run:   make run EX=01_create_join
 */
#include <stdio.h>
#include <pthread.h>

/* A thread function always takes a void * and returns a void * */
void *greet(void *arg) {
    const char *name = arg;            /* turn the void * back into what it is */
    printf("  thread says: hello, %s!\n", name);
    return NULL;
}

int main(void) {
    pthread_t tid;
    char name[] = "OS2";

    printf("main: creating a thread\n");
    int rc = pthread_create(&tid, NULL, greet, name);
    if (rc != 0) {
        fprintf(stderr, "pthread_create failed (%d)\n", rc);
        return 1;
    }

    pthread_join(tid, NULL);           /* wait for it, like waitpid for processes */
    printf("main: the thread has finished\n");
    return 0;
}
