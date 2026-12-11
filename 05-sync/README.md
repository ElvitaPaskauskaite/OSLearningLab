# 05 - Synchronisation and deadlock

When threads share data, the result can depend on the exact timing of who runs when:
a **race condition**. This chapter shows races happening, then fixes them with
mutexes, test-and-set and semaphores. It solves the classic **bounded buffer**
problem, then breaks everything again with **deadlock**.

## You'll be able to

- Explain a race condition with a concrete interleaving of machine steps.
- Compare **test-and-set** (busy waiting) with **wait and signal** (semaphores, blocking).
- Explain the bounded buffer problem and solve it with `empty`, `full` and `mutex`.
- Decide whether a given semaphore ordering can deadlock, and explain why.
- State the four deadlock conditions and how to prevent, avoid or detect deadlock.

**Before you start:** chapter 04. **Time:** 5-7 hours (the most important chapter).

> [!TIP]
> **How to work through this chapter**
> 1. **Read** this page.
> 2. **Run** the examples: `make run`. Compare the output with the code in `examples/`.
> 3. **Break** them on purpose (see "Break it" below).
> 4. **Write** the code in `exercises/`. After each function, run `make check` until every test says `[PASS]`.
> 5. **Practise** with [QUESTIONS.md](QUESTIONS.md) on paper, then open the answers.

## The idea in 5 minutes

**Race condition.** `counter++` is three steps: load, add, store. With two threads:

```
counter = 5
Thread A: LOAD  r = 5
Thread B: LOAD  r = 5
Thread B: ADD   r = 6, STORE counter = 6
Thread A: ADD   r = 6, STORE counter = 6     <- B's update is lost (should be 7)
```

The code that touches shared data is the **critical section**. A correct solution needs:

- **Mutual exclusion:** only one thread in the critical section at a time.
- **Progress:** if nobody is in it, a waiting thread gets in.
- **Bounded waiting:** no thread waits forever.

**Test-and-set:** a hardware instruction that atomically sets a flag and returns its old
value. `while (test_and_set(&lock)) ;` spins until it gets the lock. It's simple and fast
for short waits, but **wastes CPU** busy-waiting.

**Semaphores (wait and signal):** an integer `S` changed only by:

```
wait(S)   / P():   if S == 0, BLOCK (sleep); then S = S - 1
signal(S) / V():   S = S + 1; wake a blocked thread if any
```

There's no busy waiting: a blocked thread uses no CPU.

**Bounded buffer** with N slots, `empty = N`, `full = 0`, `mutex = 1`:

```
producer:                     consumer:
  wait(empty)                   wait(full)
  wait(mutex)                   wait(mutex)
    add item                      remove item
  signal(mutex)                 signal(mutex)
  signal(full)                  signal(empty)
```

The order matters. If the producer did `wait(mutex)` **before** `wait(empty)` while the buffer
is full, it would sleep holding the mutex. The consumer could then never get in to free a
slot, and both would wait forever: a **deadlock**.

**Deadlock** needs all four conditions at once:

1. **Mutual exclusion:** a resource can be held by only one thread.
2. **Hold and wait:** a thread holds one resource while waiting for another.
3. **No preemption:** a resource can't be taken away; it must be released.
4. **Circular wait:** T1 waits for T2, which waits for T1.

```mermaid
flowchart LR
    T1((Thread 1)) -- holds --> A[Lock A]
    T1 -. wants .-> B[Lock B]
    T2((Thread 2)) -- holds --> B
    T2 -. wants .-> A
```

Ways to handle it:

- **Prevention:** break a condition, e.g. always lock in the same order (breaks circular wait).
- **Avoidance:** only grant requests that keep the system in a safe state (Banker's algorithm).
- **Detection and recovery:** let it happen, find the cycle, then kill or roll back a thread.
- **Ignore it:** the "ostrich" approach most desktop OSs take.

## Walk through the examples

> [!TIP]
> Run these from this chapter's folder. Run each example, then open its code with `view` (vim, read-only). To get back to the Terminal: press `Esc`, type `:q`, press Enter. `:q` only works inside vim.

**1. A race condition**

```
make run EX=01_race
```
```
view examples/01_race.c
```

What to notice: the total is usually less than 2,000,000 and changes each run. Run it three times.

**2. Fixed with a mutex**

```
make run EX=02_mutex_fix
```
```
view examples/02_mutex_fix.c
```

What to notice: always exactly 2,000,000, because only one thread at a time can be between lock and unlock.

**3. A test-and-set spinlock**

```
make run EX=03_test_and_set
```
```
view examples/03_test_and_set.c
```

What to notice: also correct, but it reports how many times threads busy-waited: CPU time spent doing nothing useful.

**4. Producer and consumer**

```
make run EX=04_producer_consumer
```
```
view examples/04_producer_consumer.c
```

What to notice: the buffer never goes above 5 or below 0. The producer sleeps when it's full, the consumer when it's empty.

**5. A deadlock, and the fix**

```
make run EX=05_deadlock
```
```
make run EX=05_deadlock ARGS=ordered
```
```
view examples/05_deadlock.c
```

What to notice: each thread holds one lock and waits for the other, so the watchdog gives up after 2 seconds (and `make` reports `Error 1`, which is expected). With `ordered`, both lock A then B, and it finishes.

## Break it

1. Run `make run EX=01_race` five times and note how the totals vary.
2. In `04_producer_consumer.c`, change `while (count == SLOTS)` to `if`. With one producer it
   still works. Explain why `while` is the safe habit.
3. When your bounded buffer passes, swap the order of `my_sem_wait(&b->empty)` and the mutex
   lock in `bb_put`. Run `make check`. The watchdog will report it stuck: the deadlock
   from QUESTIONS.md question 4(b).

## Exercises (in this order)

1. `exercises/counter.c`: fix a race with a mutex.
2. `exercises/semaphore.c`: build a counting semaphore. (macOS doesn't support `sem_init`,
   so you're writing your own. It works the same everywhere.)
3. `exercises/bounded_buffer.c`: producer-consumer using **your** semaphore.
4. `exercises/bankers.c`: the Banker's algorithm safety check.

Run `make check`. A stuck test is stopped after 10 seconds with a hint.

## Common mistakes

- Locking but forgetting to unlock on one path, so the next thread waits forever.
- Calling `pthread_cond_wait` without holding the mutex, or with `if` instead of `while`.
- Taking `mutex` before `empty`/`full` in the bounded buffer, which deadlocks.
- Locks taken in different orders by different threads.

## Exam practice

See [QUESTIONS.md](QUESTIONS.md).

## Go further

OSTEP chapters 28-32 (locks, condition variables, semaphores, concurrency bugs).
Solve the dining philosophers problem without deadlock.
