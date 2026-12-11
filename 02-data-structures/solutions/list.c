/*
 * Chapter 02 worked solution A: ordered linked list.
 */
#include <stdlib.h>
#include "list.h"

void list_insert_ordered(ListNode **headPtr, int value) {
    ListNode *newPtr = malloc(sizeof(ListNode));
    if (newPtr == NULL) return;
    newPtr->data = value;
    newPtr->nextPtr = NULL;

    ListNode *previousPtr = NULL;
    ListNode *currentPtr = *headPtr;

    /* find the first node holding a bigger value */
    while (currentPtr != NULL && value > currentPtr->data) {
        previousPtr = currentPtr;
        currentPtr = currentPtr->nextPtr;
    }

    if (previousPtr == NULL) {          /* goes at the front */
        newPtr->nextPtr = *headPtr;
        *headPtr = newPtr;
    } else {                            /* goes between previous and current */
        previousPtr->nextPtr = newPtr;
        newPtr->nextPtr = currentPtr;
    }
}

int list_delete(ListNode **headPtr, int value) {
    if (*headPtr == NULL) return 0;                 /* empty list */

    if ((*headPtr)->data == value) {                /* delete the head */
        ListNode *tempPtr = *headPtr;
        *headPtr = (*headPtr)->nextPtr;
        free(tempPtr);
        return 1;
    }

    ListNode *previousPtr = *headPtr;               /* delete later node */
    ListNode *currentPtr = (*headPtr)->nextPtr;
    while (currentPtr != NULL && currentPtr->data != value) {
        previousPtr = currentPtr;
        currentPtr = currentPtr->nextPtr;
    }
    if (currentPtr == NULL) return 0;               /* not found */

    previousPtr->nextPtr = currentPtr->nextPtr;     /* bypass the node */
    free(currentPtr);
    return 1;
}

int list_length(const ListNode *head) {
    int n = 0;
    for (; head != NULL; head = head->nextPtr) n++;
    return n;
}

void list_free(ListNode **headPtr) {
    ListNode *currentPtr = *headPtr;
    while (currentPtr != NULL) {
        ListNode *next = currentPtr->nextPtr;   /* save before freeing */
        free(currentPtr);
        currentPtr = next;
    }
    *headPtr = NULL;
}
