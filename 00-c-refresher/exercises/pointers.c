/*
 * Chapter 00 exercises: pointers and pass-by-reference.
 * Replace each TODO with your code, then run:   make check
 * Read include/pointers.h for exactly what each function must do.
 */
#include <stdlib.h>
#include "pointers.h"

void swap(int *a, int *b) {
    /* TODO: swap the values that a and b point to */
    (void)a; (void)b;
}

void min_max(const int *arr, int n, int *min, int *max) {
    /* TODO: walk the array; write the answers through min and max */
    (void)arr; (void)n; (void)min; (void)max;
}

int *make_array(int n, int fill) {
    /* TODO: malloc n ints, fill them, return the pointer (NULL if n <= 0) */
    (void)n; (void)fill;
    return NULL;
}

void set_to_new_int(int **pp, int value) {
    /* TODO: *pp is the caller's pointer - make it point at new memory */
    (void)pp; (void)value;
}

void free_and_null(int **pp) {
    /* TODO: free(*pp), then set the caller's pointer to NULL */
    (void)pp;
}

void curve_marks(struct student *students, int n, int bonus) {
    /* TODO: use students[i].mark (or (students + i)->mark), cap at 100 */
    (void)students; (void)n; (void)bonus;
}
