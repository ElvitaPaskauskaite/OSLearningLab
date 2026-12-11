#ifndef PAGING_H
#define PAGING_H

#define MAX_FRAMES 16

/* ---- Address translation ------------------------------------------------
 * Split a logical address into (page number, offset):
 *     page   = logical / page_size        offset = logical % page_size
 * Look the page up in the page table. If valid[page] is 0 the page is not
 * in memory: a PAGE FAULT. Otherwise
 *     physical = page_table[page] * page_size + offset
 * Return 0 and set *physical on success, -1 on a page fault,
 * -2 if the page number is outside the table (0..npages-1) or logical < 0. */
int translate(int logical, int page_size, const int *page_table,
              const int *valid, int npages, int *physical);

/* ---- Page replacement ---------------------------------------------------
 * refs is a string of page names, one character each, e.g. "DECECBAECABA".
 * frames is 1..MAX_FRAMES. Memory starts empty, so the first reference to
 * each page is always a fault. Return the number of page faults. */

/* FIFO: replace the page that has been in memory LONGEST. */
int fifo_faults(const char *refs, int frames);

/* LRU: replace the page that was USED least recently. */
int lru_faults(const char *refs, int frames);

/* CLOCK (second chance): frames in a circle with a "hand" starting at frame
 * 0 and a reference bit per frame (empty frames have bit 0).
 *   hit:   set that frame's bit to 1 (the hand does not move)
 *   fault: look at the frame under the hand:
 *            bit 1 -> set it to 0, move the hand on, look again
 *            bit 0 (or empty) -> load the page here, set bit 1,
 *                                move the hand on, done */
int clock_faults(const char *refs, int frames);

#endif
