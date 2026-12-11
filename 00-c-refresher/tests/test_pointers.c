#include <stdlib.h>
#include <string.h>
#include "minitest.h"
#include "pointers.h"

int main(void) {
    int x = 3, y = 9;
    swap(&x, &y);
    CHECK_INT(x, 9, "swap must change the caller's variables: use *a and *b");
    CHECK_INT(y, 3, "save *a in a temporary before overwriting it");

    int arr[] = {7, -2, 15, 4};
    int lo = 0, hi = 0;
    min_max(arr, 4, &lo, &hi);
    CHECK_INT(lo, -2, "write the answer with *min = ...");
    CHECK_INT(hi, 15, "write the answer with *max = ...");

    int *a = make_array(5, 7);
    CHECK(a != NULL, "make_array should malloc 5 * sizeof(int) bytes");
    if (a != NULL) {
        CHECK_INT(a[0], 7, "fill every element");
        CHECK_INT(a[4], 7, "fill every element, including the last");
        free(a);
    }
    CHECK(make_array(0, 1) == NULL, "return NULL when n <= 0");

    int *p = NULL;
    set_to_new_int(&p, 42);
    CHECK(p != NULL, "assign to *pp, not pp: pp is only a copy");
    if (p != NULL) CHECK_INT(*p, 42, "store value with **pp = value");

    free_and_null(&p);
    CHECK(p == NULL, "after free, set *pp = NULL");
    free_and_null(&p);   /* must be safe to call twice */

    struct student s[2];
    strcpy(s[0].name, "Ciara"); s[0].mark = 60;
    strcpy(s[1].name, "Tomas"); s[1].mark = 98;
    curve_marks(s, 2, 5);
    CHECK_INT(s[0].mark, 65, "add the bonus to each mark");
    CHECK_INT(s[1].mark, 100, "cap marks at 100");

    return MT_SUMMARY("00 pointers");
}
