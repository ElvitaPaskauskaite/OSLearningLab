# os2-in-c

A free, self-paced, learn-by-doing companion for **Operating Systems 2** (systems programming in C):
pointers, data structures, processes, threads, synchronisation, deadlock and memory management.

Each chapter has a short lesson, examples you can run and break, exercises with automatic tests,
and exam-style practice questions.

> Status: under construction. Chapters are added week by week.

## Learning path

| Chapter | Topic | Status |
|---|---|---|
| [00-c-refresher](00-c-refresher/) | Pointers, pass-by-reference, double pointers, structs | Coming soon |
| [01-lmc](01-lmc/) | Little Man Computer: the fetch-decode-execute cycle | Coming soon |
| [02-data-structures](02-data-structures/) | Linked lists, stacks, queues | Coming soon |
| [03-processes](03-processes/) | fork, exec, wait, build a mini shell | Coming soon |
| [04-threads](04-threads/) | pthreads: create, join, passing arguments | Coming soon |
| [05-sync](05-sync/) | Race conditions, mutexes, semaphores, producer/consumer, deadlock | Coming soon |
| [06-memory](06-memory/) | Address translation, FIFO / LRU / Clock page replacement | Coming soon |

## Quick start

    git clone https://github.com/<your-username>/os2-in-c.git
    cd os2-in-c
    make          # build every chapter
    make check    # run every chapter's tests

You need a C compiler, `make` and `git`. Works on macOS and Linux (Windows: use WSL).

## About

Written by a student while studying the module, as revision and to help future students.
All code and questions are original. No lecture or lab material is included.

## Licence

MIT - see [LICENSE](LICENSE).
