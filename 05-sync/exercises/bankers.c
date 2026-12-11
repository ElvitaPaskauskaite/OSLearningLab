/*
 * Chapter 05 exercise D: the Banker's algorithm safety check.
 * Test with: make check.   Contract: include/bankers.h
 *
 * Algorithm:
 *   work[j] = available[j];  finish[i] = 0 for every process
 *   repeat n times:
 *       find the LOWEST i with finish[i] == 0 and need[i][j] <= work[j] for all j
 *       if none: return 0 (unsafe)
 *       work[j] += alloc[i][j] for all j   (i finishes and releases)
 *       finish[i] = 1; append i to safe_seq
 *   return 1 (safe)
 */
#include "bankers.h"

int bankers_is_safe(int n, int m, int available[],
                    int max[][MAX_R], int alloc[][MAX_R], int safe_seq[]) {
    /* TODO */
    (void)n; (void)m; (void)available; (void)max; (void)alloc; (void)safe_seq;
    return 0;
}
