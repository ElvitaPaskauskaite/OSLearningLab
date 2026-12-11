#ifndef COUNTER_H
#define COUNTER_H

/* Start nthreads threads (1..16). Each adds 1 to ONE shared counter,
 * per_thread times. Protect the counter with a pthread mutex so the
 * answer is always exactly nthreads * per_thread. Return the final count. */
long locked_count(int nthreads, int per_thread);

#endif
