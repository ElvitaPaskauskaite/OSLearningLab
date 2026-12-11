/*
 * 03_structs_and_arrays.c
 * Shows: structs, pointers to structs (the -> arrow), arrays decaying to
 * pointers, and pointer arithmetic. These are the building blocks of
 * every node-based data structure in chapter 02.
 * Run:   make run EX=03_structs_and_arrays
 */
#include <stdio.h>
#include <string.h>

struct student {
    char name[32];
    int  mark;
};

/* An array parameter is really a pointer to the first element */
int total(const int *values, int n) {
    int sum = 0;
    for (int i = 0; i < n; i++) {
        sum += *(values + i);   /* same as values[i] */
    }
    return sum;
}

/* Passing a pointer to a struct lets the function change it */
void add_bonus(struct student *s, int bonus) {
    s->mark += bonus;           /* s->mark is shorthand for (*s).mark */
}

int main(void) {
    int marks[] = {55, 70, 82};
    int n = sizeof(marks) / sizeof(marks[0]);

    printf("array of %d ints takes %zu bytes\n", n, sizeof(marks));
    printf("marks    = %p\n&marks[0] = %p   (same address)\n",
           (void *)marks, (void *)&marks[0]);
    printf("&marks[1] = %p   (one int = %zu bytes further on)\n",
           (void *)&marks[1], sizeof(int));
    printf("total = %d\n\n", total(marks, n));

    struct student s;
    strcpy(s.name, "Aoife");
    s.mark = 64;
    struct student *p = &s;

    add_bonus(p, 5);
    printf("%s now has %d (read through the pointer: %d)\n",
           s.name, s.mark, p->mark);
    printf("a struct student takes %zu bytes\n", sizeof(struct student));
    return 0;
}
