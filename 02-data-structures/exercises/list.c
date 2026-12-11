/*
 * Chapter 02 exercise A: an ordered linked list.   Test with: make check
 * Draw boxes and arrows on paper for each case before you code it!
 */
#include <stdlib.h>
#include "list.h"

void list_insert_ordered(ListNode **headPtr, int value) {
    /* TODO:
     * 1. malloc a new node, set its data, nextPtr = NULL
     * 2. walk with previousPtr = NULL, currentPtr = *headPtr
     *    while currentPtr != NULL && value > currentPtr->data
     * 3. if previousPtr is NULL: insert at the front (change *headPtr)
     *    else: previousPtr->nextPtr = newPtr; newPtr->nextPtr = currentPtr */
    (void)headPtr; (void)value;
}

int list_delete(ListNode **headPtr, int value) {
    /* TODO: three cases - the list is empty, the head holds value,
     * or a later node does (keep a previousPtr so you can bypass it).
     * Remember to free the removed node. */
    (void)headPtr; (void)value;
    return 0;
}

int list_length(const ListNode *head) {
    /* TODO: walk the list counting nodes */
    (void)head;
    return 0;
}

void list_free(ListNode **headPtr) {
    /* TODO: free every node (save nextPtr before free!), then *headPtr = NULL */
    (void)headPtr;
}
