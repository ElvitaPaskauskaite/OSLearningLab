#include "minitest.h"
#include "paging.h"

int main(void) {
    /* page size 1024; pages 0-4: frames 5, 2, 7, -, 3 (page 3 not in memory) */
    int table[5] = {5, 2, 7, 0, 3};
    int valid[5] = {1, 1, 1, 0, 1};
    int phys = -1;

    CHECK_INT(translate(1500, 1024, table, valid, 5, &phys), 0, "page 1 is valid");
    CHECK_INT(phys, 2 * 1024 + 476, "physical = frame * page_size + offset");
    CHECK_INT(translate(0, 1024, table, valid, 5, &phys), 0, "address 0 is page 0");
    CHECK_INT(phys, 5120, "page 0 is in frame 5");
    CHECK_INT(translate(3100, 1024, table, valid, 5, &phys), -1, "page 3 is not valid: page fault");
    CHECK_INT(translate(9000, 1024, table, valid, 5, &phys), -2, "page 8 is outside the table");
    CHECK_INT(translate(-4, 1024, table, valid, 5, &phys), -2, "negative addresses are invalid");

    const char *refs = "DECECBAECABA";
    CHECK_INT(fifo_faults(refs, 3), 9, "FIFO, 3 frames: compare with make run EX=02_pager");
    CHECK_INT(fifo_faults(refs, 4), 5, "FIFO, 4 frames");
    CHECK_INT(lru_faults(refs, 3), 8, "LRU, 3 frames: a hit must update 'last used'");
    CHECK_INT(lru_faults(refs, 4), 5, "LRU, 4 frames");
    CHECK_INT(clock_faults(refs, 3), 8, "CLOCK, 3 frames: hits set the bit, the hand clears it");
    CHECK_INT(clock_faults(refs, 4), 5, "CLOCK, 4 frames");

    const char *belady = "123412512345";
    CHECK_INT(fifo_faults(belady, 3), 9, "Belady's string, FIFO 3 frames");
    CHECK_INT(fifo_faults(belady, 4), 10, "Belady's anomaly: MORE frames, MORE faults with FIFO");

    CHECK_INT(fifo_faults("AAAA", 1), 1, "repeated page: one fault then hits");
    CHECK_INT(lru_faults("ABAB", 1), 4, "1 frame: every change of page is a fault");
    CHECK_INT(lru_faults("ABCABC", 3), 3, "enough frames: only the first 3 references fault");

    return MT_SUMMARY("06 paging");
}
