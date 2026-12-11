/*
 * Chapter 06 worked solutions.
 */
#include <string.h>
#include "paging.h"

int translate(int logical, int page_size, const int *page_table,
              const int *valid, int npages, int *physical) {
    if (logical < 0) return -2;
    int page = logical / page_size;
    int offset = logical % page_size;
    if (page >= npages) return -2;          /* outside the process's space */
    if (!valid[page]) return -1;            /* not in memory: page fault   */
    *physical = page_table[page] * page_size + offset;
    return 0;
}

static int find(const char *frame, int frames, char page) {
    for (int f = 0; f < frames; f++)
        if (frame[f] == page) return f;
    return -1;
}

int fifo_faults(const char *refs, int frames) {
    char frame[MAX_FRAMES];
    int next = 0, faults = 0;               /* next = oldest frame */
    memset(frame, 0, sizeof frame);         /* 0 = empty */

    for (int t = 0; refs[t] != '\0'; t++) {
        if (find(frame, frames, refs[t]) >= 0) continue;   /* hit */
        frame[next] = refs[t];              /* empty frames fill in order too */
        next = (next + 1) % frames;
        faults++;
    }
    return faults;
}

int lru_faults(const char *refs, int frames) {
    char frame[MAX_FRAMES];
    int last_used[MAX_FRAMES];
    int faults = 0;
    memset(frame, 0, sizeof frame);

    for (int t = 0; refs[t] != '\0'; t++) {
        int f = find(frame, frames, refs[t]);
        if (f >= 0) { last_used[f] = t; continue; }        /* hit */

        int victim = find(frame, frames, 0);                /* empty frame? */
        if (victim < 0) {
            victim = 0;
            for (int i = 1; i < frames; i++)
                if (last_used[i] < last_used[victim]) victim = i;
        }
        frame[victim] = refs[t];
        last_used[victim] = t;
        faults++;
    }
    return faults;
}

int clock_faults(const char *refs, int frames) {
    char frame[MAX_FRAMES];
    int refbit[MAX_FRAMES] = {0};
    int hand = 0, faults = 0;
    memset(frame, 0, sizeof frame);

    for (int t = 0; refs[t] != '\0'; t++) {
        int f = find(frame, frames, refs[t]);
        if (f >= 0) { refbit[f] = 1; continue; }           /* hit */

        while (refbit[hand] == 1) {                         /* second chance */
            refbit[hand] = 0;
            hand = (hand + 1) % frames;
        }
        frame[hand] = refs[t];
        refbit[hand] = 1;
        hand = (hand + 1) % frames;
        faults++;
    }
    return faults;
}
