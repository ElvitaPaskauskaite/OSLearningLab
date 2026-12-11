#ifndef STACK_H
#define STACK_H

/* A stack built from linked nodes. LIFO: last in, first out.
 * The caller keeps   StackNode *top = NULL;   and passes &top to change it. */
typedef struct StackNode {
    int data;
    struct StackNode *nextPtr;
} StackNode;

/* Put value on top of the stack. */
void push(StackNode **topPtr, int value);

/* Remove the top node, free it and return its value.
 * If the stack is empty, return 0 and change nothing. */
int pop(StackNode **topPtr);

/* Return 1 if the stack is empty, else 0. */
int is_empty(const StackNode *top);

/* Return the top value without removing it (0 if empty). */
int peek(const StackNode *top);

#endif
