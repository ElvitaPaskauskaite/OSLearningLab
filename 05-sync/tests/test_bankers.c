#include "minitest.h"
#include "bankers.h"

/* Check that seq really is a safe order by replaying it. */
static int replay_ok(int n, int m, int *avail, int max[][MAX_R], int alloc[][MAX_R], int *seq) {
    int work[MAX_R], used[MAX_P] = {0};
    for (int j = 0; j < m; j++) work[j] = avail[j];
    for (int k = 0; k < n; k++) {
        int i = seq[k];
        if (i < 0 || i >= n || used[i]) return 0;
        for (int j = 0; j < m; j++) if (max[i][j] - alloc[i][j] > work[j]) return 0;
        for (int j = 0; j < m; j++) work[j] += alloc[i][j];
        used[i] = 1;
    }
    return 1;
}

int main(void) {
    /* 5 processes, 3 resource types (A, B, C) */
    int avail[MAX_R] = {3, 3, 2};
    int max[MAX_P][MAX_R]   = {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}};
    int alloc[MAX_P][MAX_R] = {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}};
    int seq[MAX_P] = {-1, -1, -1, -1, -1};

    CHECK_INT(bankers_is_safe(5, 3, avail, max, alloc, seq), 1,
              "this classic state is SAFE: need = max - alloc, compare with work");
    CHECK(replay_ok(5, 3, avail, max, alloc, seq),
          "safe_seq must be an order in which every process can finish");
    CHECK(seq[0] == 1 && seq[1] == 3 && seq[2] == 0 && seq[3] == 2 && seq[4] == 4,
          "always pick the LOWEST numbered process that fits: P1 P3 P0 P2 P4");

    int avail2[MAX_R] = {0, 1, 0};   /* same state with fewer free resources */
    CHECK_INT(bankers_is_safe(5, 3, avail2, max, alloc, seq), 0,
              "with available = (0,1,0) no process can finish: UNSAFE");

    int avail3[MAX_R] = {1};
    int max3[MAX_P][MAX_R]   = {{1}, {1}};
    int alloc3[MAX_P][MAX_R] = {{0}, {1}};
    CHECK_INT(bankers_is_safe(2, 1, avail3, max3, alloc3, seq), 1, "tiny safe case");
    CHECK(seq[0] == 0 && seq[1] == 1, "P0 fits first (lowest number), then P1");

    return MT_SUMMARY("05 bankers");
}
