/*
 * 02_array_stack.c
 * Shows: a stack is an IDEA (last in, first out), not one piece of code.
 * Here it is built on a fixed array. Your exercise builds the same idea
 * from linked nodes, which can grow without limit.
 * Run:   make run EX=02_array_stack
 */
#include <stdio.h>

#define CAPACITY 5

int items[CAPACITY];
int top = -1;               /* index of the top item; -1 means empty */

int push(int value) {
    if (top == CAPACITY - 1) return 0;   /* full: "stack overflow" */
    items[++top] = value;
    return 1;
}

int pop(int *value) {
    if (top == -1) return 0;             /* empty: "stack underflow" */
    *value = items[top--];
    return 1;
}

int main(void) {
    for (int v = 1; v <= 6; v++) {
        if (push(v * 10)) printf("push %d\n", v * 10);
        else              printf("push %d FAILED: stack full\n", v * 10);
    }
    int v;
    while (pop(&v)) printf("pop  %d\n", v);   /* comes out reversed */
    puts("stack empty");
    return 0;
}
