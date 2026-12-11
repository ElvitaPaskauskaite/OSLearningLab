#ifndef MY_SEMAPHORE_H
#define MY_SEMAPHORE_H

#include <pthread.h>

/* A counting semaphore built from a mutex and a condition variable.
 * (macOS does not support unnamed POSIX semaphores - sem_init() fails -
 * so building your own is both portable and a great way to learn.) */
typedef struct {
    int value;              /* how many "permits" are available */
    pthread_mutex_t lock;   /* protects value                   */
    pthread_cond_t  cond;   /* where waiting threads sleep      */
} my_sem;

void my_sem_init(my_sem *s, int value);
void my_sem_wait(my_sem *s);     /* P(): wait until value > 0, then value-- */
void my_sem_post(my_sem *s);     /* V(): value++, wake one waiting thread    */
void my_sem_destroy(my_sem *s);

#endif
