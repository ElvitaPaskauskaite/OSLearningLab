# 06 - Exam-style practice questions

**1.** A system uses 2 KB (2048-byte) pages. The page table says: page 0 is in frame 4,
page 1 is in frame 9, page 2 is not in memory. Translate the logical addresses 1000, 2500
and 5000, showing the page number and offset each time, and say what the OS does for any
that can't be translated.

<details><summary>Answer</summary>

- **1000:** page 1000 / 2048 = 0, offset 1000. Frame 4: 4 × 2048 + 1000 = **9192**.
- **2500:** page 1, offset 2500 − 2048 = 452. Frame 9: 9 × 2048 + 452 = **18884**.
- **5000:** page 2, offset 5000 − 4096 = 904. Page 2's valid bit is 0, so this is a
  **page fault**: the hardware traps to the OS, which finds a free frame (or evicts a page),
  loads page 2 from disk, updates the page table and restarts the instruction.

The offset never changes; only the page number is swapped for a frame number.
</details>

**2.** The OS needs a victim frame. Frame X: referenced 0, modified 1. Frame Y: referenced 0,
modified 0. Frame Z: referenced 1, modified 0. Which frame is cheapest to evict, and why?
Explain what each bit records, and what it means if a page's valid (status) bit is 0.

<details><summary>Answer</summary>

**Y.** It hasn't been used recently (referenced 0) and hasn't been written to (modified 0),
so it can be overwritten at once. X is also old, but it is dirty: it must be written back to
disk first. Z was used recently, so it will probably be needed again soon.

- **Referenced (use) bit:** set by the hardware on every access and cleared by the OS from
  time to time. It approximates "used recently" (used by Clock).
- **Modified (dirty) bit:** set on a write. A dirty page must be saved before its frame is reused.
- **Valid / status bit = 0:** the page isn't in a frame. Touching it causes a page fault.
</details>

**3.** Using FIFO with 3 frames, find the number of page faults for the references
`D E C E C B A E C A B A`. Show your working. How many faults are there with 4 frames?

<details><summary>Answer</summary>

```
ref:  D  E  C  E  C  B  A  E  C  A  B  A
f1:   D  D  D  D  D  B  B  B  C  C  C  C
f2:   .  E  E  E  E  E  A  A  A  A  B  B
f3:   .  .  C  C  C  C  C  E  E  E  E  A
      *  *  *        *  *  *  *     *  *
```

**9 faults** with 3 frames; with 4 frames, **5**. Check both with
`make run EX=02_pager ARGS="fifo 3 DECECBAECABA"` (and `fifo 4`).
</details>

**4.** Three frames hold pages P (reference bit 1), Q (bit 0) and R (bit 1). The clock hand
points at P. Page S is requested and isn't in memory. Show the bits and the hand after each
step until S is loaded, then explain why this approximates LRU.

<details><summary>Answer</summary>

1. Hand at P, bit 1: clear it to 0 (second chance) and move to Q.
2. Hand at Q, bit 0: **Q is the victim**. Load S there with bit 1, and move the hand to R.

Result: P 0, S 1, R 1, hand at R. Pages used recently have their bit set, so the hand passes
them by at least once, while a page nobody touched since the last sweep is replaced. That
keeps recently used pages in memory, like LRU, but costs only one bit per frame instead of a
timestamp on every access.
</details>
