# 02 - Data structures: linked lists, stacks and queues

Operating systems are full of these: the ready queue of processes waiting for the CPU,
the call stack of every program, lists of free memory blocks. All of them are
**nodes joined by pointers**.

## You'll be able to

- Draw and code an ordered insert into a linked list (front, middle, end).
- Delete a node from anywhere in a list without losing the rest of it.
- Build a stack (LIFO) and a queue (FIFO) from linked nodes, including the empty cases.
- Trace stack or list code by hand and give its exact output.

**Before you start:** chapter 00 (especially `**`). **Time:** 4-6 hours.

> [!TIP]
> **How to work through this chapter**
> 1. **Read** this page.
> 2. **Run** the examples: `make run`. Compare the output with the code in `examples/`.
> 3. **Break** them on purpose (see "Break it" below).
> 4. **Write** the code in `exercises/`. After each function, run `make check` until every test says `[PASS]`.
> 5. **Practise** with [QUESTIONS.md](QUESTIONS.md) on paper, then open the answers.

## The idea in 5 minutes

A **node** holds data and a pointer to the next node. The last node points to `NULL`.

```
head -> [10|*] -> [20|*] -> [30|NULL]
```

**Ordered insert of 25:** walk with two pointers, `previousPtr` and `currentPtr`,
until `currentPtr` holds a bigger value. Then:

```
previous=[20]     current=[30]
newPtr->nextPtr     = currentPtr     [25] -> [30]
previousPtr->nextPtr = newPtr        [20] -> [25]
```

If `previousPtr` is still `NULL`, the new node goes at the front, which changes
`head`. That's why the function takes `ListNode **headPtr`.

**Delete 20:** find it with `previousPtr`/`currentPtr`, then bypass it with
`previousPtr->nextPtr = currentPtr->nextPtr` and `free(currentPtr)`.

**Stack** (push/pop at the same end, the top):

```mermaid
flowchart LR
    top --> n3["3"] --> n2["2"] --> n1["1"] --> null["NULL"]
```

**Queue** (enqueue at the tail, dequeue at the head):

```mermaid
flowchart LR
    head --> q1["1"] --> q2["2"] --> q3["3"] --> null["NULL"]
    tail --> q3
```

When the last node is dequeued, **both** head and tail must become `NULL`.

## Run it

```
make run
```

The examples show front insert and list walking, then the same stack and queue ideas
built on **arrays**, so you can compare them with the linked versions you'll write.

## Break it

1. In `01_linked_list_walk.c`, swap the two lines in `insert_front`. Draw what happens:
   the new node ends up pointing at itself.
2. In the freeing loop, call `free(head)` before saving `head->nextPtr`. It may still
   "work", but it reads freed memory. Build with `make CFLAGS="-g -fsanitize=address"` to catch it.
3. In `02_array_stack.c`, change `CAPACITY` to 2 and watch the overflow messages.

## Exercises

Three files: `exercises/list.c`, `exercises/stack.c`, `exercises/queue.c`.
Contracts are in `include/`. Run `make check` after each one.

## Common mistakes

- Losing the rest of the list by overwriting a pointer before saving it.
- Forgetting the empty-list case: dereferencing a `NULL` head crashes.
- Deleting the head without updating `*headPtr`.
- Dequeuing the last node but leaving `tail` pointing at freed memory.
- Using a node after `free`.

## Exam practice

See [QUESTIONS.md](QUESTIONS.md).

## Go further

Make the list generic with `void *data`, or add `list_reverse` (iteratively, with three pointers).
