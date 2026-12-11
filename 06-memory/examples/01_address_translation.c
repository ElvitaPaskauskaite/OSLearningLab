/*
 * 01_address_translation.c
 * Shows: how the MMU turns a logical (virtual) address into a physical one
 * using a page table, and what a page fault is.
 * Run:   make run EX=01_address_translation
 *        make run EX=01_address_translation ARGS="5000 9000 300"
 */
#include <stdio.h>
#include <stdlib.h>

#define PAGE_SIZE 1024        /* 1 KB pages: offset is the low 10 bits */
#define NPAGES    8

/* page table: page -> frame, plus a valid (present) bit per page */
int frame_of[NPAGES] = { 5, 2, 7, 0, 3, 0, 0, 0 };
int valid[NPAGES]    = { 1, 1, 1, 0, 1, 0, 0, 0 };

void translate(int logical) {
    int page = logical / PAGE_SIZE;      /* same as logical >> 10   */
    int offset = logical % PAGE_SIZE;    /* same as logical & 1023  */

    printf("logical %5d -> page %d, offset %4d -> ", logical, page, offset);
    if (page >= NPAGES) {
        printf("OUT OF RANGE (segmentation fault)\n");
    } else if (!valid[page]) {
        printf("PAGE FAULT: page %d is not in memory, the OS must load it\n", page);
    } else {
        int physical = frame_of[page] * PAGE_SIZE + offset;
        printf("frame %d -> physical %5d\n", frame_of[page], physical);
    }
}

int main(int argc, char *argv[]) {
    printf("page size %d bytes, %d pages\n\n", PAGE_SIZE, NPAGES);
    printf("page | frame | valid\n");
    for (int p = 0; p < NPAGES; p++)
        printf("%4d | %5d | %d\n", p, frame_of[p], valid[p]);
    printf("\n");

    if (argc > 1) {
        for (int i = 1; i < argc; i++) translate(atoi(argv[i]));
    } else {
        int demo[] = { 0, 1500, 2100, 3100, 4500, 9000 };
        for (int i = 0; i < 6; i++) translate(demo[i]);
    }
    return 0;
}
