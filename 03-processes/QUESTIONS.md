# 03 - Exam-style practice questions

**1.** Draw and explain the five-state process model.

<details><summary>Answer</summary>

States: New, Ready, Running, Waiting (Blocked), Terminated.
- New → Ready when admitted.
- Ready → Running when the scheduler dispatches it.
- Running → Ready on an interrupt or when its time slice ends.
- Running → Waiting when it requests I/O or waits for an event.
- Waiting → Ready when the event completes.
- Running → Terminated on exit.

Only one process per CPU can be Running at a time.
</details>

**2.** How many times is "hi" printed? Explain.

```c
int main(void) { fork(); fork(); fork(); printf("hi\n"); return 0; }
```

<details><summary>Answer</summary>

8. Each fork doubles the number of processes (1 → 2 → 4 → 8), and every process runs the printf.
</details>

**3.** Explain what a zombie process is and how it is removed.

<details><summary>Answer</summary>

A zombie is a process that has terminated but whose parent has not yet called `wait`/`waitpid`.
Its PCB entry stays in the process table holding its exit status. The parent "reaps" it by
calling `wait`. If the parent exits first, `init` adopts the child and reaps it.
</details>

**4.** What is the purpose of the PCB, and what does it contain?

<details><summary>Answer</summary>

It's the OS's record of a process, used to manage it and to save/restore it on a context switch.
It contains the PID (and parent PID), process state, program counter, CPU registers, scheduling
info (priority, queue pointers), memory-management info (page table / limits), accounting info,
and I/O status (open files).
</details>
