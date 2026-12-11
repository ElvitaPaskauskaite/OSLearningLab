/*
 * Chapter 00 worked solutions. Try the exercises first!
 */
#include <stdlib.h>
#include "pointers.h"

void swap(int *a, int *b) {
    int tmp = *a;      /* save the value a points to */
    *a = *b;
    *b = tmp;
}

void min_max(const int *arr, int n, int *min, int *max) {
    *min = arr[0];     /* start with the first element */
    *max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] < *min) *min = arr[i];
        if (arr[i] > *max) *max = arr[i];
    }
}

int *make_array(int n, int fill) {
    if (n <= 0) return NULL;
    int *arr = malloc(n * sizeof(int));
    if (arr == NULL) return NULL;   /* malloc can fail */
    for (int i = 0; i < n; i++) arr[i] = fill;
    return arr;
}

void set_to_new_int(int **pp, int value) {
    *pp = malloc(sizeof(int));  /* changes the CALLER's pointer */
    if (*pp != NULL) **pp = value;
}

void free_and_null(int **pp) {
    free(*pp);                  /* free(NULL) is allowed and does nothing */
    *pp = NULL;
}

void curve_marks(struct student *students, int n, int bonus) {
    for (int i = 0; i < n; i++) {
        students[i].mark += bonus;
        if (students[i].mark > 100) students[i].mark = 100;
    }
}
