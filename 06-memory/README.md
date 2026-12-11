# 06 - Memory: address translation and page replacement

Every address your program uses is a **logical (virtual)** address. The hardware's
**MMU** translates it into a **physical** address in RAM, page by page. When a page
isn't in RAM, a **page fault** occurs and the OS must load it, usually by
throwing another page out. Which page to throw out is the **page replacement** problem.

## You'll be able to

- Translate a logical address to a physical one with a worked example.
- Explain each field in a page table entry.
- Work FIFO, LRU and Clock by hand and count the page faults.
- Explain Belady's anomaly.

**Before you start:** chapter 00. **Time:** 3-4 hours.

> [!TIP]
> **How to work through this chapter**
> 1. **Read** this page.
> 2. **Run** the examples: `make run`. Compare the output with the code in `examples/`.
> 3. **Break** them on purpose (see "Break it" below).
> 4. **Write** the code in `exercises/`. After each function, run `make check` until every test says `[PASS]`.
> 5. **Practise** with [QUESTIONS.md](QUESTIONS.md) on paper, then open the answers.

## The idea in 5 minutes

**Paging:** logical memory is split into fixed-size **pages**, and physical memory into
same-size **frames**. Any page can go in any free frame, which avoids external fragmentation.

```
logical address 1500, page size 1024
  page   = 1500 / 1024 = 1
  offset = 1500 % 1024 = 476
  page table[1] = frame 2
  physical = 2 * 1024 + 476 = 2524
```

```mermaid
flowchart LR
    L["logical: page 1 | offset 476"] --> PT["page table<br/>page 1 -> frame 2"] --> P["physical: frame 2 | offset 476 = 2524"]
```

With a power-of-two page size, page = high bits and offset = low bits (e.g.
`addr >> 10` and `addr & 1023` for 1 KB pages).

**Page table entry fields:**

| Field | Purpose |
|---|---|
| Frame number | Where the page is in physical memory |
| Valid / present (status) bit | 1 = page is in RAM; 0 = access causes a page fault |
| Reference (use) bit | Set by hardware on every access; used by Clock/LRU approximations |
| Modified (dirty) bit | Set on a write; a dirty page must be written to disk before eviction |
| Protection bits | Read / write / execute permissions |

**Replacement algorithms:**

- **FIFO:** evict the page that arrived first. Simple, but it can evict busy pages, and it
  suffers **Belady's anomaly** (more frames can mean *more* faults: try `123412512345`).
- **Optimal:** evict the page not needed for the longest time. Impossible in practice
  (needs the future), so it's used as a benchmark.
- **LRU:** evict the page unused for the longest time. Good, but expensive to track exactly.
- **Clock (second chance):** approximates LRU cheaply. Each frame has a reference bit, set on
  use. The hand sweeps round: a bit of 1 is cleared (second chance) and the hand moves on;
  the first frame with bit 0 is replaced.

## Walk through the examples

> [!TIP]
> Run these from this chapter's folder. Run each example, then open its code with `view` (vim, read-only). To get back to the Terminal: press `Esc`, type `:q`, press Enter. `:q` only works inside vim.

**1. Logical to physical addresses**

```
make run EX=01_address_translation
```
```
make run EX=01_address_translation ARGS="1500 3100 4500"
```
```
view examples/01_address_translation.c
```

What to notice: page = address / 1024 and offset = address % 1024. Only the page becomes a frame; the offset stays the same. Page 3 isn't valid, so 3100 is a page fault.

**2. FIFO, LRU and Clock step by step**

```
make run EX=02_pager ARGS="fifo 3 DECECBAECABA"
```
```
make run EX=02_pager ARGS="lru 3 DECECBAECABA"
```
```
make run EX=02_pager ARGS="fifo 4 123412512345"
```
```
view examples/02_pager.c
```

What to notice: `*` marks a page fault. LRU gets 8 faults here and FIFO 9. The last one shows Belady's anomaly: FIFO with 4 frames gets 10 faults, more than with 3 frames.

Use the pager to check your hand-worked answers, not to replace them.

## Break it

1. Run FIFO on `123412512345` with 3 then 4 frames and explain Belady's anomaly.
2. Find a reference string where LRU beats FIFO, and one where they tie.
3. In `01_address_translation.c`, change `PAGE_SIZE` to 2048. Which addresses change frame or fault?

## Exercises

`exercises/paging.c`: `translate`, `fifo_faults`, `lru_faults` and `clock_faults`.
Run `make check`.

## Common mistakes

- Counting the first loads into empty frames as hits (they're faults).
- In LRU, not updating "last used" on a hit (that makes it FIFO).
- In Clock, moving the hand on a hit (only faults move it).
- Mixing up page (logical) and frame (physical) numbers.

## Exam practice

See [QUESTIONS.md](QUESTIONS.md).

## Go further

OSTEP chapters 18-22 (paging, TLBs, swapping policies). Add OPTIMAL to the pager.
