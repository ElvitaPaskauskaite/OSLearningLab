/*
 * Chapter 02 exercise C: a queue with head and tail pointers.
 * Test with: make check
 */
#include <stdlib.h>
#include "queue.h"

void enqueue(QueueNode **headPtr, QueueNode **tailPtr, int value) {
    /* TODO: malloc a node with nextPtr = NULL.
     * If the queue is empty (*headPtr == NULL) the new node is the head.
     * Otherwise link it after the current tail: (*tailPtr)->nextPtr = newPtr.
     * Either way it becomes the new tail. */
    (void)headPtr; (void)tailPtr; (void)value;
}

int dequeue(QueueNode **headPtr, QueueNode **tailPtr) {
    /* TODO: if empty return 0. Save the head node and its value,
     * move *headPtr on, and if the queue is now empty set *tailPtr = NULL.
     * Free the saved node and return the value. */
    (void)headPtr; (void)tailPtr;
    return 0;
}

int queue_is_empty(const QueueNode *head) {
    /* TODO */
    (void)head;
    return 1;
}
