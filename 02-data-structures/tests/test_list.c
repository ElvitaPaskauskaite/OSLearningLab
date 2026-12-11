#include "minitest.h"
#include "list.h"

/* Copy the list into an array so we can compare it. Stops after max. */
static int to_array(const ListNode *p, int *out, int max) {
    int n = 0;
    for (; p != NULL && n < max; p = p->nextPtr) out[n++] = p->data;
    return n;
}

int main(void) {
    ListNode *head = NULL;
    int a[16];

    int ins[] = {30, 10, 50, 20, 40, 10};
    for (int i = 0; i < 6; i++) list_insert_ordered(&head, ins[i]);
    int n = to_array(head, a, 16);
    CHECK_INT(n, 6, "every insert must add exactly one node");
    int want[] = {10, 10, 20, 30, 40, 50};
    int ok = (n == 6);
    for (int i = 0; ok && i < 6; i++) ok = (a[i] == want[i]);
    CHECK(ok, "list must be 10 10 20 30 40 50: check front, middle and end inserts");
    CHECK_INT(list_length(head), 6, "list_length counts every node");

    CHECK_INT(list_delete(&head, 10), 1, "deleting the head returns 1");
    CHECK_INT(list_delete(&head, 30), 1, "deleting from the middle returns 1");
    CHECK_INT(list_delete(&head, 50), 1, "deleting the last node returns 1");
    CHECK_INT(list_delete(&head, 99), 0, "value not in list: return 0");
    n = to_array(head, a, 16);
    CHECK(n == 3 && a[0] == 10 && a[1] == 20 && a[2] == 40,
          "after deletes the list should be 10 20 40");

    list_free(&head);
    CHECK(head == NULL, "list_free must set the caller's head to NULL");
    CHECK_INT(list_delete(&head, 1), 0, "deleting from an empty list returns 0");
    CHECK_INT(list_length(head), 0, "an empty list has length 0");

    return MT_SUMMARY("02 linked list");
}
