/*
 * Chapter 02 worked solution C: linked queue with head and tail.
 */
#include <stdlib.h>
#include "queue.h"

void enqueue(QueueNode **headPtr, QueueNode **tailPtr, int value) {
    QueueNode *newPtr = malloc(sizeof(QueueNode));
    if (newPtr == NULL) return;
    newPtr->data = value;
    newPtr->nextPtr = NULL;

    if (*headPtr == NULL) {          /* empty: new node is also the head */
        *headPtr = newPtr;
    } else {
        (*tailPtr)->nextPtr = newPtr; /* link after the old tail */
    }
    *tailPtr = newPtr;
}

int dequeue(QueueNode **headPtr, QueueNode **tailPtr) {
    if (*headPtr == NULL) return 0;
    QueueNode *tempPtr = *headPtr;
    int value = tempPtr->data;
    *headPtr = tempPtr->nextPtr;
    if (*headPtr == NULL) *tailPtr = NULL;   /* queue is now empty */
    free(tempPtr);
    return value;
}

int queue_is_empty(const QueueNode *head) {
    return head == NULL;
}
