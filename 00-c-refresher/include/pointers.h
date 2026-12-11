#ifndef POINTERS_H
#define POINTERS_H

struct student {
    char name[32];
    int  mark;
};

/* Swap the two ints that a and b point to. */
void swap(int *a, int *b);

/* Find the smallest and largest of arr[0..n-1] and store them in *min and
 * *max ("output parameters"). n is at least 1. */
void min_max(const int *arr, int n, int *min, int *max);

/* Return a NEW array of n ints (use malloc), every element set to fill.
 * Return NULL if n <= 0. The caller frees it. */
int *make_array(int n, int fill);

/* Make the CALLER's pointer point at a newly malloc'd int holding value. */
void set_to_new_int(int **pp, int value);

/* Free whatever the caller's pointer points to and set the pointer to NULL,
 * so it cannot be used by mistake afterwards. Safe if *pp is already NULL. */
void free_and_null(int **pp);

/* Add bonus to every student's mark, but never above 100. */
void curve_marks(struct student *students, int n, int bonus);

#endif
