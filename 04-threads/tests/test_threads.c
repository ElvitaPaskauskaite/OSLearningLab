#include <stdlib.h>
#include "minitest.h"
#include "threads.h"

int main(void) {
    int results[MAX_THREADS] = {0};
    fill_squares(results, 8);
    int ok = 1;
    for (int k = 0; k < 8; k++) if (results[k] != k * k) ok = 0;
    CHECK(ok, "results[k] must be k*k for k = 0..7: give each thread its own struct");

    int n = 100000;
    int *arr = malloc(n * sizeof(int));
    long want = 0;
    for (int i = 0; i < n; i++) { arr[i] = i % 7 - 3; want += arr[i]; }
    CHECK_INT(parallel_sum(arr, n, 1), want, "1 thread: sum the whole array");
    CHECK_INT(parallel_sum(arr, n, 4), want, "4 threads: join ALL before adding partials");
    CHECK_INT(parallel_sum(arr, 10, 3), -6,
              "slices must cover every element even when n % nthreads != 0");
    CHECK_INT(parallel_sum(arr, n, 16), want, "16 threads");

    int small[] = {1, -2, 3, 4, 5, 6, 7};
    parallel_square(small, 7, 3);
    CHECK(small[0] == 1 && small[1] == 4 && small[6] == 49,
          "every element squared exactly once");
    CHECK_INT(small[3], 16, "check the slice boundaries");

    free(arr);
    return MT_SUMMARY("04 threads");
}
