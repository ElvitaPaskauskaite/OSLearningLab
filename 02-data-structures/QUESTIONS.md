# 02 - Exam-style practice questions

**1.** A linked queue holds 4 (at the head) then 9 (at the tail). Draw `head`, `tail` and
every `nextPtr` after each of these steps, and say which pointers change each time:
(a) `enqueue 7`, (b) `dequeue`, (c) `dequeue`, (d) `dequeue`.

<details><summary>Answer</summary>

- **(a)** A new node holding 7 is made with `nextPtr = NULL`. The old tail (9) is linked to
  it, `tail->nextPtr = newPtr`, then `tail = newPtr`. `head` does not change.
  `head -> 4 -> 9 -> 7 <- tail`.
- **(b)** Returns 4. `head` moves to 9 and the old node is freed. `tail` does not change.
- **(c)** Returns 9. `head` moves to 7.
- **(d)** Returns 7. `head` becomes NULL, so the queue is empty and `tail` **must also** be
  set to NULL. Otherwise it still points at freed memory, and the next enqueue writes into it.
</details>

**2.** An ordered list holds `3 -> 8 -> 15 -> 21`. Show `previousPtr` and `currentPtr` at
each step of: (a) deleting 15, (b) then deleting 3, (c) then trying to delete 10.
Which of these changes the caller's head pointer?

<details><summary>Answer</summary>

- **(a)** The head (3) is not 15. Walk: previous=3, current=8; then previous=8, current=15.
  Match: `previousPtr->nextPtr = currentPtr->nextPtr` makes 8 point at 21, then
  `free(currentPtr)`. List: `3 -> 8 -> 21`.
- **(b)** The head holds 3: save it in a temp pointer, set `*headPtr = head->nextPtr` (now 8),
  free the temp. List: `8 -> 21`. **Only this step changes the head pointer**, which is why
  the function takes `ListNode **headPtr`.
- **(c)** previous=8, current=21. 21 > 10, so the walk can stop: 10 is not in the list.
  Nothing changes and the function reports "not found".
</details>

**3.** A stack holds 3 (top), 2, 1. Give the output of:

```c
push(&top, 7);
printf("%d ", pop(&top));
printf("%d ", pop(&top));
push(&top, 5);
printf("%d ", pop(&top));
printf("%d\n", peek(top));
```

<details><summary>Answer</summary>

`7 3 5 2`. Push 7 gives 7,3,2,1. The pops print 7, then 3. Push 5 gives 5,2,1.
Pop prints 5; peek then shows 2.
</details>
