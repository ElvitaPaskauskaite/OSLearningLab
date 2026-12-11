/*
 * Chapter 06 exercises: address translation and page replacement.
 * Test with: make check.   Contracts: include/paging.h
 * Tip: work a small example on paper first, then check it with
 *      make run EX=02_pager ARGS="fifo 3 ABCB"
 */
#include <string.h>
#include "paging.h"

int translate(int logical, int page_size, const int *page_table,
              const int *valid, int npages, int *physical) {
    /* TODO: page = logical / page_size; offset = logical % page_size;
     * range check (-2), valid check (-1), then compute *physical */
    (void)logical; (void)page_size; (void)page_table; (void)valid;
    (void)npages; (void)physical;
    return -2;
}

int fifo_faults(const char *refs, int frames) {
    /* TODO: keep char frame[MAX_FRAMES] and a "next victim" index that goes
     * round in a circle: with FIFO, pages leave in the order they arrived. */
    (void)refs; (void)frames;
    return 0;
}

int lru_faults(const char *refs, int frames) {
    /* TODO: for each frame also remember the step it was LAST USED.
     * On a hit, update it. On a fault with no empty frame, replace the
     * frame with the smallest last-used step. */
    (void)refs; (void)frames;
    return 0;
}

int clock_faults(const char *refs, int frames) {
    /* TODO: frame[], refbit[] and a hand. Follow the rules in paging.h. */
    (void)refs; (void)frames;
    return 0;
}
