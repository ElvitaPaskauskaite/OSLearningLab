# OS Learning Lab

[![build and test](https://github.com/ElvitaPaskauskaite/OSLearningLab/actions/workflows/ci.yml/badge.svg)](https://github.com/ElvitaPaskauskaite/OSLearningLab/actions/workflows/ci.yml)

A free, self-paced, **learn-by-doing** companion for a second-year **Operating Systems**
module: systems programming in C, data structures, processes, threads, synchronisation,
deadlock and memory management.

Every chapter has:

- a short **lesson** (`README.md`) with diagrams,
- **examples** you can run and break,
- **exercises** with automatic tests (`make check` prints PASS/FAIL with hints),
- worked **solutions**, and
- original **exam-style questions** with hidden answers (`QUESTIONS.md`).

## Start here

1. Set up your computer: [SETUP.md](SETUP.md). macOS, Linux, Windows (WSL), or no install
   at all with GitHub Codespaces.
2. Follow the chapters in order: [LEARNING_PATH.md](LEARNING_PATH.md).

```
git clone https://github.com/ElvitaPaskauskaite/OSLearningLab.git
cd OSLearningLab
make                     # build every example
cd 00-c-refresher
make run                 # run this chapter's examples
make check               # test your exercise answers
```

## Chapters

| # | Chapter | You'll build | Time |
|---|---|---|---|
| 00 | [C refresher](00-c-refresher/) | Pointer and pass-by-reference functions | 2-3 h |
| 01 | [Little Man Computer](01-lmc/) | A full LMC simulator (fetch-decode-execute) | 2-3 h |
| 02 | [Data structures](02-data-structures/) | Ordered linked list, stack, queue | 4-6 h |
| 03 | [Processes](03-processes/) | The core of a Unix shell (fork, exec, wait) | 3-4 h |
| 04 | [Threads](04-threads/) | Multi-threaded sum and map with pthreads | 3-4 h |
| 05 | [Synchronisation and deadlock](05-sync/) | Mutex counter, semaphore, bounded buffer, Banker's algorithm | 5-7 h |
| 06 | [Memory](06-memory/) | Address translation, FIFO / LRU / Clock simulator | 3-4 h |

## Useful commands (inside any chapter)

| Command | What it does |
|---|---|
| `make run` | Build and run every example |
| `make run EX=name ARGS="..."` | Run one example with arguments |
| `make check` | Test your code in `exercises/` |
| `make check-solutions` | Test the worked solutions |
| `make clean` | Delete the `build/` folder |

## About

Written by a student while studying the module, as revision and to help the students who come
after. All code and questions are original; no lecture, lab or exam material is included.
Found a mistake or something unclear? See [CONTRIBUTING.md](CONTRIBUTING.md).

## Licence

MIT. See [LICENSE](LICENSE).
