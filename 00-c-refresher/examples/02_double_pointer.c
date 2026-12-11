/*
 * 02_double_pointer.c
 * Shows: to change a POINTER inside a function, pass the ADDRESS of the
 * pointer (a pointer to a pointer, int **). This is exactly why stack and
 * linked-list functions are called like push(&top, 5).
 * Run:   make run EX=02_double_pointer
 */
#include <stdio.h>
#include <stdlib.h>

/* WRONG: p is a copy of the caller's pointer */
void make_box_wrong(int *p, int value) {
    p = malloc(sizeof(int));   /* only the local copy changes */
    *p = value;
}   /* the caller never sees this memory (a memory leak) */

/* RIGHT: pp holds the ADDRESS of the caller's pointer */
void make_box(int **pp, int value) {
    *pp = malloc(sizeof(int)); /* *pp IS the caller's pointer */
    if (*pp == NULL) {
        perror("malloc");
        exit(1);
    }
    **pp = value;              /* the int it points to */
}

int main(void) {
    int *box = NULL;

    make_box_wrong(box, 42);
    printf("after make_box_wrong: box = %p\n", (void *)box);

    make_box(&box, 42);
    printf("after make_box:       box = %p, *box = %d\n", (void *)box, *box);

    free(box);
    return 0;
}
