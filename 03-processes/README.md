# 03 - Processes: fork, exec, wait (and a mini shell)

A **process** is a program in execution: its code, its memory, its open files, and a
**Process Control Block (PCB)** where the OS keeps its state. On Unix, every
process except the first is created by another process calling `fork()`.

## You'll be able to

- Draw the process state diagram and explain each transition.
- Say what `fork()` returns in the parent and in the child, and count the processes `fork(); fork();` creates.
- Explain exec, wait, zombies and orphans.
- Write the core of a shell: parse a line, then fork, exec and wait.

**Before you start:** chapter 00. **Time:** 3-4 hours.

> [!TIP]
> **How to work through this chapter**
> 1. **Read** this page.
> 2. **Run** the examples: `make run`. Compare the output with the code in `examples/`.
> 3. **Break** them on purpose (see "Break it" below).
> 4. **Write** the code in `exercises/`. After each function, run `make check` until every test says `[PASS]`.
> 5. **Practise** with [QUESTIONS.md](QUESTIONS.md) on paper, then open the answers.

## The idea in 5 minutes

**Process states:**

```mermaid
stateDiagram-v2
    [*] --> New
    New --> Ready: admitted
    Ready --> Running: scheduler dispatch
    Running --> Ready: interrupt / time slice over
    Running --> Waiting: I/O or event wait
    Waiting --> Ready: I/O or event done
    Running --> Terminated: exit
```

**The PCB** holds the PID, state, program counter, CPU registers, memory info, open
files and scheduling info. On a context switch, the OS saves one PCB and loads another.

**fork, exec, wait:** this is how a shell runs `ls -l`.

```
shell ── fork() ──> child (a copy of the shell)
  │                   └── execvp("ls", ...)   the copy becomes ls
  └── waitpid() ...... waits ...... ls exits ──> shell gets the exit status
```

- `fork()` returns **0 in the child**, the **child's PID in the parent**, and **-1** on failure.
- After fork, parent and child have **separate copies** of memory: changing `x` in one
  doesn't affect the other.
- `exec` replaces the program; it only returns if it failed.
- **Zombie:** the child has exited, but the parent hasn't called `wait` yet.
- **Orphan:** the parent exited first; the child is adopted by `init`/`launchd`.

## Run it

```
make run
make run EX=03_exec_wait ARGS="echo hello"
./build/05_mini_shell
```

In the mini shell, try `ls -l`, `cd ..`, `pwd`, `sleep 3 &`, `ls | wc -l` and `exit`.
In another Terminal tab, `ps -o pid,ppid,stat,comm` shows the processes it creates.

## Break it

1. In `02_fork_count.c`, add a third `fork();`. How many lines print now, and why?
2. In `01_fork_basics.c`, remove `fflush(stdout)` and run with `make run EX=01_fork_basics | cat`.
   "before fork" prints twice. The output buffer was copied into the child.
3. In `05_mini_shell.c`, comment out the parent's `close(fd[1])` in `run_pipeline`. `ls | wc -l`
   now hangs forever. Why?

## Exercises

`exercises/shell.c`: `parse_line`, `strip_background` and `run_command`.
Run `make check`.

## Common mistakes

- Thinking `fork()` returns the parent's PID to the child (it returns 0).
- Forgetting the `NULL` at the end of the argv passed to `execvp`.
- Never calling `wait`, which leaves zombies behind.
- Running `cd` as a child process: the child changes directory, then exits.

## Exam practice

See [QUESTIONS.md](QUESTIONS.md).

## Go further

OSTEP chapters 4-5 ("The Abstraction: The Process", "Interlude: Process API"). Add output
redirection (`ls > out.txt`) to the mini shell using `open` and `dup2`.
