#include "minitest.h"
#include "stack.h"

int main(void) {
    StackNode *top = NULL;
    CHECK(is_empty(top), "a NULL top means the stack is empty");

    push(&top, 1); push(&top, 2); push(&top, 3);
    CHECK(!is_empty(top), "after pushes the stack is not empty");
    CHECK_INT(peek(top), 3, "the last value pushed is on top");
    CHECK_INT(pop(&top), 3, "pop returns the top value (LIFO)");
    CHECK_INT(pop(&top), 2, "pop must move top to the next node");
    push(&top, 9);
    CHECK_INT(pop(&top), 9, "push after pop still works");
    CHECK_INT(pop(&top), 1, "the first value pushed comes out last");
    CHECK(is_empty(top), "after popping everything top is NULL");
    CHECK_INT(pop(&top), 0, "popping an empty stack returns 0 safely");

    return MT_SUMMARY("02 stack");
}
