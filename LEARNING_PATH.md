# Learning path

Work through the chapters in order; each builds on the ones before.
Copy this checklist into your own notes and tick it off as you go.

## How to do a chapter

1. Read the chapter's `README.md`.
2. `make run` and read each example. Predict the output **before** you run it.
3. Do the "Break it" experiments.
4. Write the exercises in `exercises/` until `make check` passes. Only then look at `solutions/`.
5. Answer `QUESTIONS.md` on paper, *then* open the answers.

## Checklist

- [ ] **00 C refresher:** pointers, `&` and `*`, `**`, structs (2-3 h)
- [ ] **01 LMC:** fetch-decode-execute, registers, tracing programs (2-3 h)
- [ ] **02 Data structures:** ordered list insert/delete, stack, queue (4-6 h)
- [ ] **03 Processes:** states, PCB, fork/exec/wait, zombies, a mini shell (3-4 h)
- [ ] **04 Threads:** `pthread_create` arguments, join, splitting work (3-4 h)
- [ ] **05 Synchronisation:** races, mutex, test-and-set, semaphores, bounded buffer, deadlock, Banker's (5-7 h)
- [ ] **06 Memory:** address translation, page table fields, FIFO/LRU/Clock, Belady (3-4 h)

## Before an exam

- Redo every `QUESTIONS.md` without looking at your notes.
- Trace `05-sync/QUESTIONS.md` question 4 (the semaphore deadlock) until you can do it in your sleep.
- Work three page-replacement strings by hand and check them with
  `cd 06-memory && make run EX=02_pager ARGS="lru 3 YOURSTRING"`.
