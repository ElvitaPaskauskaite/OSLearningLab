# 00 - Exam-style practice questions

Write your answer on paper first, then open the answer.

**1.** A function `void reset(int n) { n = 0; }` is called as `reset(score);` where
`score` holds 42. Afterwards `score` is still 42. Explain why, rewrite the function and the
call so that `score` becomes 0, and draw memory before and after the call.

<details><summary>Answer</summary>

C passes a copy: `n` is a new variable holding 42, so setting it to 0 leaves `score` alone.
Fix: pass the address and write through it.

```c
void reset(int *n) { *n = 0; }
reset(&score);
```

Drawing: `score` at some address, say 0x100, holding 42; `n` holds 0x100; `*n = 0` stores
0 at 0x100. Marks go to the copy idea, `&` in the call, `*` in the function, and the diagram.
</details>

**2.** A program keeps `Node *head = NULL;`. A teammate writes
`void insert_front(Node *head, int v)`, which mallocs a node and sets `head = newNode;`.
After three calls, `head` in `main` is still `NULL`. Explain what went wrong and fix it.

<details><summary>Answer</summary>

`insert_front` received a copy of the pointer. Setting `head = newNode` changed only that
copy, so the caller's `head` stayed NULL and every new node was leaked. Pass the address of
the caller's pointer:

```c
void insert_front(Node **headPtr, int v) {
    Node *newNode = malloc(sizeof(Node));
    newNode->data = v;
    newNode->nextPtr = *headPtr;
    *headPtr = newNode;
}
insert_front(&head, 5);
```

Draw: `headPtr -> head -> node`.
</details>

**3.** What does this print? Explain.

```c
int a = 4;
int *p = &a;
int **q = &p;
**q = 10;
printf("%d %d\n", a, *p);
```

<details><summary>Answer</summary>

`10 10`. `q` points to `p`, `p` points to `a`. `**q` follows both arrows to `a` and stores
10 there, and `*p` reads the same variable.
</details>
