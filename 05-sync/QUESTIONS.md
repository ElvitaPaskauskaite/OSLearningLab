# 05 - Exam-style practice questions

**1.** Two threads each run `balance = balance - 10;` once, starting from `balance = 100`.
Give an order of their machine steps that ends with 90 instead of 80, and explain how a
mutex prevents it.

<details><summary>Answer</summary>

The statement is three steps: load, subtract, store.

```
Thread A: LOAD  r = 100
Thread B: LOAD  r = 100
Thread B: SUB   r = 90,  STORE balance = 90
Thread A: SUB   r = 90,  STORE balance = 90     <- B's withdrawal is lost
```

The result depends on when the context switch happens, so the bug comes and goes. Wrapping
the statement in `pthread_mutex_lock` / `pthread_mutex_unlock` makes it a critical section:
only one thread can be between lock and unlock, so the three steps can't interleave.
</details>

**2.** A spinlock built on test-and-set and a semaphore can both protect a critical section.
For each one, say what a waiting thread does with the CPU, and give a situation where each is
the better choice.

<details><summary>Answer</summary>

- **Test-and-set spinlock:** the waiting thread loops `while (test_and_set(&lock));`,
  **busy-waiting** and using CPU the whole time. Good for very short critical sections on a
  multi-core machine, where waiting is shorter than the cost of sleeping and waking.
- **Semaphore (wait and signal):** `wait` **blocks** the thread, so it sleeps on a queue
  and uses no CPU until `signal` wakes it. Better when the wait might be long, such as
  waiting for a buffer slot or for I/O.
</details>

**3.** A print server has room for 8 queued jobs. Explain which threads are the producers
and which are the consumers, the three things that must never happen, and which semaphore
prevents each.

<details><summary>Answer</summary>

Programs sending documents are **producers**; the printer thread is the **consumer**.

- A producer must not add a job when all 8 slots are full: `empty` (starts at 8).
- The consumer must not take a job when there are none: `full` (starts at 0).
- Two threads must not change the queue at the same time: `mutex` (starts at 1).
</details>

**4.** A buffer has 2 slots: `empty = 2, full = 0, mutex = 1`.

```
Producer:                      Consumer:
  wait(empty)                    wait(full)
  wait(mutex)                    wait(mutex)
  add item                       remove item
  signal(mutex)                  signal(mutex)
  signal(full)                   signal(empty)
```

(a) The producer tries to add 3 items before the consumer runs. Trace the semaphore values.
Where does the producer stop, and why is that **not** a deadlock?
(b) Someone swaps the producer's first two lines, so it does `wait(mutex)` before
`wait(empty)`. Repeat (a). What happens now?

<details><summary>Answer</summary>

**(a)** Item 1: empty 2→1, mutex 1→0→1, full 0→1. Item 2: empty 1→0, full 1→2. Item 3:
`wait(empty)` with empty = 0, so the producer **blocks**, holding nothing. The consumer can
still run: `wait(full)` 2→1, `wait(mutex)` succeeds, it removes an item, `signal(mutex)`,
then `signal(empty)` 0→1, which wakes the producer. Waiting is not deadlock, because the
thread that can wake it is free to run.

**(b)** Items 1 and 2 go in as before. Item 3: `wait(mutex)` succeeds (mutex = 0), then
`wait(empty)` blocks **while holding the mutex**. The consumer does `wait(full)` (succeeds),
then `wait(mutex)` and blocks. Each waits for the other: **deadlock**. All four conditions
hold: mutual exclusion, hold and wait, no preemption, circular wait. The rule: wait on the
counting semaphore first, and take the mutex last.
</details>

**5.** List the four necessary conditions for deadlock and one way to prevent each.

<details><summary>Answer</summary>

- **Mutual exclusion:** make resources shareable where possible (e.g. read-only files).
- **Hold and wait:** request all resources at once, or release everything before requesting more.
- **No preemption:** if a request can't be granted, release what you hold (or let the OS preempt).
- **Circular wait:** number the resources and always request them in increasing order.
</details>
