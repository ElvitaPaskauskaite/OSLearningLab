#ifndef LIST_H
#define LIST_H

typedef struct ListNode {
    int data;
    struct ListNode *nextPtr;
} ListNode;

/* Insert value so the list stays in ASCENDING order (duplicates allowed).
 * headPtr is the address of the caller's head pointer, because inserting
 * at the front must change the head. */
void list_insert_ordered(ListNode **headPtr, int value);

/* Delete the FIRST node holding value, wherever it is (front, middle, end)
 * and free it. Return 1 if a node was deleted, 0 if value was not found. */
int list_delete(ListNode **headPtr, int value);

/* Number of nodes in the list. */
int list_length(const ListNode *head);

/* Free every node and set the caller's head to NULL. */
void list_free(ListNode **headPtr);

#endif
