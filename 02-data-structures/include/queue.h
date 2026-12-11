#ifndef QUEUE_H
#define QUEUE_H

/* A queue built from linked nodes. FIFO: first in, first out.
 * Two pointers: head (where we dequeue) and tail (where we enqueue),
 * so both operations are O(1). */
typedef struct QueueNode {
    int data;
    struct QueueNode *nextPtr;
} QueueNode;

/* Add value at the TAIL. If the queue was empty, head must change too. */
void enqueue(QueueNode **headPtr, QueueNode **tailPtr, int value);

/* Remove the HEAD node, free it and return its value. If that empties the
 * queue, tail must become NULL too. Empty queue: return 0, change nothing. */
int dequeue(QueueNode **headPtr, QueueNode **tailPtr);

/* Return 1 if the queue is empty, else 0. */
int queue_is_empty(const QueueNode *head);

#endif
