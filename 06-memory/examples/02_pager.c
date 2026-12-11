/*
 * 02_pager.c
 * Shows: FIFO, LRU and CLOCK page replacement step by step, as a table you
 * can compare with your hand-worked exam answers.
 * Run:   make run EX=02_pager
 *        make run EX=02_pager ARGS="lru 3 DECECBAECABA"
 *        make run EX=02_pager ARGS="fifo 4 123412512345"   (Belady's anomaly)
 */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAXF 16
#define MAXR 64

int main(int argc, char *argv[]) {
    const char *algo = argc > 1 ? argv[1] : "fifo";
    int nf = argc > 2 ? atoi(argv[2]) : 3;
    const char *refs = argc > 3 ? argv[3] : "DECECBAECABA";
    int nr = (int)strlen(refs);

    if (nf < 1 || nf > MAXF || nr > MAXR ||
        (strcmp(algo, "fifo") && strcmp(algo, "lru") && strcmp(algo, "clock"))) {
        fprintf(stderr, "usage: %s fifo|lru|clock FRAMES REFERENCES\n", argv[0]);
        return 1;
    }

    char frame[MAXF];          /* page in each frame, '.' = empty         */
    int  loaded[MAXF];         /* step it was loaded (FIFO)               */
    int  used[MAXF];           /* step it was last used (LRU)             */
    int  refbit[MAXF];         /* reference bit (CLOCK)                   */
    int  hand = 0;
    char table[MAXF][MAXR];    /* table[f][step] for printing             */
    char fault[MAXR];
    int  faults = 0;

    for (int f = 0; f < nf; f++) { frame[f] = '.'; loaded[f] = used[f] = -1; refbit[f] = 0; }

    for (int t = 0; t < nr; t++) {
        char page = refs[t];
        int hit = -1;
        for (int f = 0; f < nf; f++) if (frame[f] == page) hit = f;

        if (hit >= 0) {
            used[hit] = t;
            refbit[hit] = 1;
            fault[t] = ' ';
        } else {
            int victim = -1;
            if (strcmp(algo, "clock") == 0) {
                while (refbit[hand] == 1) {          /* second chance */
                    refbit[hand] = 0;
                    hand = (hand + 1) % nf;
                }
                victim = hand;
                hand = (hand + 1) % nf;
            } else {
                for (int f = 0; f < nf && victim < 0; f++)
                    if (frame[f] == '.') victim = f;  /* free frame first */
                if (victim < 0) {
                    victim = 0;
                    for (int f = 1; f < nf; f++) {
                        int *age = strcmp(algo, "fifo") == 0 ? loaded : used;
                        if (age[f] < age[victim]) victim = f;
                    }
                }
            }
            frame[victim] = page;
            loaded[victim] = used[victim] = t;
            refbit[victim] = 1;
            fault[t] = '*';
            faults++;
        }
        for (int f = 0; f < nf; f++) table[f][t] = frame[f];
    }

    printf("%s with %d frames\n\nRef:   ", algo, nf);
    for (int t = 0; t < nr; t++) printf("  %c", refs[t]);
    printf("\n");
    for (int f = 0; f < nf; f++) {
        printf("Frame%-2d", f + 1);
        for (int t = 0; t < nr; t++) printf("  %c", table[f][t]);
        printf("\n");
    }
    printf("Fault  ");
    for (int t = 0; t < nr; t++) printf("  %c", fault[t]);
    printf("\nTotal page faults: %d\n", faults);
    return 0;
}
