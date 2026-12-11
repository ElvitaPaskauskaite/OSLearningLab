/*
 * Chapter 02 exercise B: a stack from linked nodes.   Test with: make check
 */
#include <stdlib.h>
#include "stack.h"

void push(StackNode **topPtr, int value) {
    /* TODO: malloc a node; it points at the old top; it becomes the new top */
    (void)topPtr; (void)value;
}

int pop(StackNode **topPtr) {
    /* TODO: if empty return 0. Otherwise save the top node and its value,
     * move *topPtr to the next node, free the saved node, return the value */
    (void)topPtr;
    return 0;
}

int is_empty(const StackNode *top) {
    /* TODO */
    (void)top;
    return 1;
}

int peek(const StackNode *top) {
    /* TODO */
    (void)top;
    return 0;
}
