#include "minitest.h"
#include "queue.h"

int main(void) {
    QueueNode *head = NULL, *tail = NULL;
    CHECK(queue_is_empty(head), "a NULL head means the queue is empty");

    enqueue(&head, &tail, 1);
    CHECK(head != NULL && head == tail, "with one node, head and tail point to it");
    enqueue(&head, &tail, 2);
    enqueue(&head, &tail, 3);
    CHECK(tail != NULL && tail->data == 3, "tail is the last value enqueued");
    CHECK_INT(dequeue(&head, &tail), 1, "dequeue returns the OLDEST value (FIFO)");
    CHECK_INT(dequeue(&head, &tail), 2, "dequeue moves head along");
    enqueue(&head, &tail, 4);
    CHECK_INT(dequeue(&head, &tail), 3, "order is kept after mixing operations");
    CHECK_INT(dequeue(&head, &tail), 4, "the last value comes out last");
    CHECK(head == NULL, "after the last dequeue head is NULL");
    CHECK(tail == NULL, "after the last dequeue tail must ALSO be NULL");
    CHECK_INT(dequeue(&head, &tail), 0, "dequeue on an empty queue returns 0 safely");
    enqueue(&head, &tail, 5);
    CHECK(head != NULL && head == tail && head->data == 5,
          "enqueue works again after emptying");
    dequeue(&head, &tail);

    return MT_SUMMARY("02 queue");
}
