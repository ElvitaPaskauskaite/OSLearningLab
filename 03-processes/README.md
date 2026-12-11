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

## Walk through the examples

> [!TIP]
> Run these from this chapter's folder. Run each example, then open its code with `view` (vim, read-only). To get back to the Terminal: press `Esc`, type `:q`, press Enter. `:q` only works inside vim.

**1. fork returns twice**

```
make run EX=01_fork_basics
```
```
view examples/01_fork_basics.c
```

What to notice: the child sees `fork()` return 0 and the parent sees the child's PID. The child changes its own copy of `x`; the parent's `x` stays 100.

**2. Counting processes**

```
make run EX=02_fork_count
```
```
view examples/02_fork_count.c
```

What to notice: two forks print four lines, from four different PIDs. Each fork doubles the number of processes.

**3. fork + exec + wait, like a shell**

```
make run EX=03_exec_wait ARGS="echo hello"
```
```
view examples/03_exec_wait.c
```

What to notice: the child replaces itself with `echo`, and the parent waits, then prints the child's exit status.

**4. A zombie process**

```
make run EX=04_zombie
```
```
view examples/04_zombie.c
```

What to notice: the first `ps` shows STAT `Z`: the child has exited but nobody has waited for it. After `waitpid`, it's gone.

**5. A mini shell**

```
./build/05_mini_shell
```

Try `ls -l`, `cd ..`, `pwd`, `sleep 3 &`, `ls | wc -l`, then `exit`. Read the code afterwards:

```
view examples/05_mini_shell.c
```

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
