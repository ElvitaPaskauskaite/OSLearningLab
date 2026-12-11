/*
 * 01_linked_list_walk.c
 * Shows: building a linked list by inserting at the FRONT, walking it with
 * a current pointer, and what the nodes look like in memory.
 * (Ordered insert and delete-from-anywhere are your exercise.)
 * Run:   make run EX=01_linked_list_walk
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct ListNode {
    int data;
    struct ListNode *nextPtr;
} ListNode;

/* Front insert: the new node points at the old head, then becomes the head.
 * We pass &head because the head pointer itself changes. */
void insert_front(ListNode **headPtr, int value) {
    ListNode *newPtr = malloc(sizeof(ListNode));
    if (newPtr == NULL) { perror("malloc"); exit(1); }
    newPtr->data = value;
    newPtr->nextPtr = *headPtr;   /* 1. new node -> old first node */
    *headPtr = newPtr;            /* 2. head -> new node            */
}

void print_list(const ListNode *currentPtr) {
    if (currentPtr == NULL) { puts("List is empty."); return; }
    while (currentPtr != NULL) {
        printf("%d|%p --> ", currentPtr->data, (void *)currentPtr->nextPtr);
        currentPtr = currentPtr->nextPtr;   /* step along the chain */
    }
    puts("NULL");
}

int contains(const ListNode *currentPtr, int value) {
    for (; currentPtr != NULL; currentPtr = currentPtr->nextPtr)
        if (currentPtr->data == value) return 1;
    return 0;
}

int main(void) {
    ListNode *head = NULL;
    print_list(head);

    int values[] = {30, 20, 10};
    for (int i = 0; i < 3; i++) {
        insert_front(&head, values[i]);
        printf("after inserting %d:  ", values[i]);
        print_list(head);
    }
    printf("\ncontains 20? %s\ncontains 99? %s\n",
           contains(head, 20) ? "yes" : "no", contains(head, 99) ? "yes" : "no");

    /* free every node: save next BEFORE freeing the current one */
    while (head != NULL) {
        ListNode *next = head->nextPtr;
        free(head);
        head = next;
    }
    return 0;
}
