/*
 * Chapter 02 worked solution B: linked stack.
 */
#include <stdlib.h>
#include "stack.h"

void push(StackNode **topPtr, int value) {
    StackNode *newPtr = malloc(sizeof(StackNode));
    if (newPtr == NULL) return;
    newPtr->data = value;
    newPtr->nextPtr = *topPtr;   /* new node -> old top */
    *topPtr = newPtr;            /* top -> new node     */
}

int pop(StackNode **topPtr) {
    if (*topPtr == NULL) return 0;
    StackNode *tempPtr = *topPtr;
    int value = tempPtr->data;
    *topPtr = tempPtr->nextPtr;
    free(tempPtr);
    return value;
}

int is_empty(const StackNode *top) {
    return top == NULL;
}

int peek(const StackNode *top) {
    return top == NULL ? 0 : top->data;
}
