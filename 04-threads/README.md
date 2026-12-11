# 04 - Threads: create, pass arguments, join

A **thread** is a separate path of execution *inside* a process. Threads in one process
share its code, global data, heap and open files, but each thread has its own
**stack, registers and program counter**. That makes threads cheaper than processes
and lets them work on the same data, which is both powerful and dangerous (chapter 05).

## You'll be able to

- Explain single-threaded vs multi-threaded processes, with a diagram.
- Name and explain all four arguments of `pthread_create`.
- Predict what a thread program prints, with and without `pthread_join`.
- Split work across threads and combine the results safely.

**Before you start:** chapters 00 and 03. **Time:** 3-4 hours.

> [!TIP]
> **How to work through this chapter**
> 1. **Read** this page.
> 2. **Run** the examples: `make run`. Compare the output with the code in `examples/`.
> 3. **Break** them on purpose (see "Break it" below).
> 4. **Write** the code in `exercises/`. After each function, run `make check` until every test says `[PASS]`.
> 5. **Practise** with [QUESTIONS.md](QUESTIONS.md) on paper, then open the answers.

## The idea in 5 minutes

```
 single-threaded process              multi-threaded process
 +-------------------------+          +----------------------------------+
 | code | data | files     |          | code | data | files   (SHARED)  |
 | registers | stack       |          | regs  | regs  | regs             |
 |   one thread ~~~>       |          | stack | stack | stack            |
 +-------------------------+          |  ~~>  |  ~~>  |  ~~>  (PRIVATE)  |
                                      +----------------------------------+
```

**Benefits:** responsiveness (one thread blocks, others continue), resource sharing,
cheaper to create and switch than processes, and using several CPU cores.

```c
int pthread_create(pthread_t *tid,               // 1. the new thread's ID is stored here
                   const pthread_attr_t *attr,   // 2. attributes; NULL = defaults
                   void *(*start_routine)(void *),// 3. function the thread runs
                   void *arg);                    // 4. the ONE argument passed to it
// returns 0 on success, an error number otherwise
```

`pthread_join(tid, NULL)` blocks until that thread finishes, much like `waitpid` for
processes. If `main` returns without joining, **the whole process ends**, and any thread
still running is killed mid-way.

## Run it

```
make run
make run EX=02_join_or_not ARGS=join
make run EX=05_sum_to_n ARGS=10
make run EX=05_sum_to_n ARGS="10 20"
```

## Break it

1. In `02_join_or_not.c`, change the sleep to `usleep(0)`. Run it 10 times without `join`.
   Sometimes the worker finishes first, sometimes not. That's a **race**.
2. In `03_args_and_results.c`, give every thread `&jobs[0]`. What happens to the totals?
3. In the exercise, once `fill_squares` passes, change it to pass `&i` instead of a struct.
   Run `make check` a few times. Why do the results go wrong?

## Exercises

`exercises/threads.c`: `fill_squares`, `parallel_sum` and `parallel_square`.
Run `make check`.

## Common mistakes

- Passing the address of a loop variable (`&i`) to several threads.
- Reading a thread's result before joining it.
- Returning a pointer to a local variable from a thread function.
- Forgetting `-pthread` when compiling (the Makefile adds it for you).

## Exam practice

See [QUESTIONS.md](QUESTIONS.md).

## Go further

OSTEP chapters 26-27 ("Concurrency: An Introduction", "Interlude: Thread API").
Time `parallel_sum` on 100 million numbers with 1, 2, 4 and 8 threads.
