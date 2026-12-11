/*
 * Chapter 05 worked solution D: Banker's algorithm safety check.
 */
#include "bankers.h"

int bankers_is_safe(int n, int m, int available[],
                    int max[][MAX_R], int alloc[][MAX_R], int safe_seq[]) {
    int work[MAX_R];
    int finish[MAX_P] = {0};

    for (int j = 0; j < m; j++) work[j] = available[j];

    for (int step = 0; step < n; step++) {
        int chosen = -1;
        for (int i = 0; i < n && chosen < 0; i++) {
            if (finish[i]) continue;
            int fits = 1;
            for (int j = 0; j < m; j++)
                if (max[i][j] - alloc[i][j] > work[j]) fits = 0;   /* need > work */
            if (fits) chosen = i;
        }
        if (chosen < 0) return 0;          /* nobody can finish: UNSAFE */

        for (int j = 0; j < m; j++)        /* it finishes and releases all */
            work[j] += alloc[chosen][j];
        finish[chosen] = 1;
        safe_seq[step] = chosen;
    }
    return 1;
}
