/*
 * 03_circular_queue.c
 * Shows: a queue (first in, first out) on a fixed array that wraps around,
 * so space freed at the front can be reused. Your exercise builds a queue
 * from linked nodes with head and tail pointers instead.
 * Run:   make run EX=03_circular_queue
 */
#include <stdio.h>

#define CAPACITY 4

int items[CAPACITY];
int head = 0, tail = 0, count = 0;

int enqueue(int value) {
    if (count == CAPACITY) return 0;
    items[tail] = value;
    tail = (tail + 1) % CAPACITY;   /* wrap around to 0 at the end */
    count++;
    return 1;
}

int dequeue(int *value) {
    if (count == 0) return 0;
    *value = items[head];
    head = (head + 1) % CAPACITY;
    count--;
    return 1;
}

void show(void) {
    printf("   [");
    for (int i = 0; i < CAPACITY; i++) printf(" %c", i == head ? 'H' : ' ');
    printf(" ]  head=%d tail=%d count=%d\n", head, tail, count);
}

int main(void) {
    int v;
    for (int i = 1; i <= 3; i++) { enqueue(i); printf("enqueue %d\n", i); }
    show();
    dequeue(&v); printf("dequeue -> %d\n", v);
    dequeue(&v); printf("dequeue -> %d\n", v);
    show();
    for (int i = 4; i <= 6; i++) { enqueue(i); printf("enqueue %d\n", i); }
    show();   /* tail has wrapped around */
    while (dequeue(&v)) printf("dequeue -> %d\n", v);
    return 0;
}
