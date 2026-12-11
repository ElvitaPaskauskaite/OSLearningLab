# 04 - Exam-style practice questions

**1.** A music app freezes while it downloads a large album. Explain how moving the download
into a second thread fixes this. Say what the two threads share and what each one keeps for
itself, and draw the process before and after.

<details><summary>Answer</summary>

With one thread, the program has a single flow of control: while it waits for the network,
nothing else runs, so the screen freezes. With two threads, the download thread can block
while the interface thread keeps responding.

- **Shared** by both threads: the code, global data, heap and open files (so the download
  thread can put the songs where the interface can show them).
- **Private** to each thread: its own program counter, registers and stack.

Other benefits worth naming: cheaper to create and switch than a process, and the threads
can run on different cores. The drawing shows one box of shared code/data/files with one
stack inside it, then the same box with two stacks and two program counters.
</details>

**2.** This line starts a thread:

```c
pthread_create(&workers[2], NULL, resize_image, &jobs[2]);
```

Say what each of the four arguments does, and why the last one points into an array of structs.

<details><summary>Answer</summary>

- `&workers[2]`: where the new thread's ID is stored, used later by `pthread_join(workers[2], NULL)`.
- `NULL`: thread attributes (stack size, detached or not). NULL means the defaults.
- `resize_image`: the function the new thread runs. It must take a `void *` and return a `void *`.
- `&jobs[2]`: the single argument passed to `resize_image`. A thread function takes only one
  pointer, so several values (which image, what size) are packed into a struct. Each thread
  gets **its own** struct, so threads don't overwrite each other's inputs.

`pthread_create` returns 0 on success.
</details>

**3.** For `examples/05_sum_to_n.c`, what is printed by `./05_sum_to_n abc` and by
`./05_sum_to_n 10 20`? Then delete the `pthread_join` line and run `./05_sum_to_n 10`:
list every result you might see, and explain why.

<details><summary>Answer</summary>

- `./05_sum_to_n abc`: `argc` is 2, so the thread runs. `atoi("abc")` is 0, so the loop never
  runs: `sum of 1..abc = 0`.
- `./05_sum_to_n 10 20`: `argc` is 3, not 2, so it prints the usage message and exits with 1.
- Without the join, `main` does not wait. It may print before the thread starts (`= 0`), while
  it is part-way through (a partial sum), or after it finishes (`= 55`). When `main` returns,
  the whole process ends and the thread is killed. The result depends on scheduling, which
  is why the join is needed.
</details>
