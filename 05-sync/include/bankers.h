#ifndef BANKERS_H
#define BANKERS_H

#define MAX_P 10   /* max processes      */
#define MAX_R 5    /* max resource types */

/* The Banker's algorithm safety check (deadlock AVOIDANCE).
 * n processes, m resource types.
 *   available[j]  free instances of resource j
 *   max[i][j]     most of resource j process i may ever need
 *   alloc[i][j]   how many it holds now
 *   need = max - alloc
 * A state is SAFE if there is an order in which every process can get its
 * remaining need, finish, and release everything it holds.
 * Return 1 if safe and write that order (process numbers) into safe_seq;
 * return 0 if unsafe.
 * When several processes could run next, pick the LOWEST numbered one. */
int bankers_is_safe(int n, int m, int available[],
                    int max[][MAX_R], int alloc[][MAX_R], int safe_seq[]);

#endif
