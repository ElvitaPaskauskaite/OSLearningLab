/*
 * 01_pass_by_value.c
 * Shows: C passes arguments BY VALUE. A function gets a COPY, so changing
 * the copy does not change the caller's variable. Passing a POINTER
 * (an address) lets the function change the original.
 * Run:   make run EX=01_pass_by_value
 */
#include <stdio.h>

void swap_copies(int a, int b) {
    int tmp = a;
    a = b;
    b = tmp;
    printf("  inside swap_copies:  a=%d b=%d\n", a, b);
}

void swap_pointers(int *a, int *b) {
    int tmp = *a;   /* *a means "the int that a points to" */
    *a = *b;
    *b = tmp;
}

int main(void) {
    int x = 1, y = 2;

    printf("start:                 x=%d y=%d\n", x, y);
    swap_copies(x, y);
    printf("after swap_copies:     x=%d y=%d\n", x, y);
    swap_pointers(&x, &y);  /* &x means "the address of x" */
    printf("after swap_pointers:   x=%d y=%d\n", x, y);

    printf("\nx lives at %p, y lives at %p\n", (void *)&x, (void *)&y);
    return 0;
}
