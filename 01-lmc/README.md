# 01 - The Little Man Computer: fetch, decode, execute

The LMC is a pretend computer simple enough to hold in your head. It shows what
every real CPU does billions of times a second: **fetch** an instruction,
**decode** it, **execute** it, repeat.

## You'll be able to

- Describe the fetch-decode-execute cycle step by step, naming each register.
- Trace an LMC program by hand and predict its output.
- Build a working LMC simulator in C.

**Before you start:** chapter 00. **Time:** 2-3 hours.

> [!TIP]
> **How to work through this chapter**
> 1. **Read** this page.
> 2. **Run** the examples: `make run`. Compare the output with the code in `examples/`.
> 3. **Break** them on purpose (see "Break it" below).
> 4. **Write** the code in `exercises/`. After each function, run `make check` until every test says `[PASS]`.
> 5. **Practise** with [QUESTIONS.md](QUESTIONS.md) on paper, then open the answers.

## The idea in 5 minutes

Picture a little man in a room with 100 numbered **mailboxes** (memory), a
**calculator** (the accumulator), a **counter** showing which mailbox to read
next (the program counter), an **in-tray** and an **out-tray**.

```mermaid
flowchart LR
    F["FETCH<br/>IR,AR = mem[PC]<br/>PC = PC + 1"] --> D["DECODE<br/>opcode = IR<br/>address = AR"] --> E["EXECUTE<br/>ADD/SUB/STA/LDA,<br/>branch, INP/OUT, HLT"] --> F
```

1. **Fetch:** read the instruction in the mailbox the program counter points to.
   Copy it into the instruction register (opcode) and address register (address).
   Add 1 to the program counter.
2. **Decode:** the hundreds digit is the opcode; the last two digits are the address.
3. **Execute:** do it. `ADD 99` adds mailbox 99 to the accumulator; `BRZ 4` sets
   the program counter to 4 if the accumulator is zero, which is how loops and `if`s work.

Instruction set: see the table at the top of `include/lmc.h`.

Notice the program counter is incremented during **fetch**, so a branch only
has to overwrite it.

## Walk through the examples

> [!TIP]
> Run these from this chapter's folder. Run each example, then open its code with `view` (vim, read-only). To get back to the Terminal: press `Esc`, type `:q`, press Enter. `:q` only works inside vim.

**1. One fetch-decode-execute cycle at a time**

```
make run EX=lmc_trace
```
```
make run EX=lmc_trace ARGS="10 32"
```
```
view examples/lmc_trace.c
```

What to notice: each row is one cycle. The program counter moves on during fetch, the instruction splits into opcode (hundreds digit) and address (last two digits), and the accumulator changes during execute. With `10 32` the output is 42.

## Break it

1. In `examples/lmc_trace.c`, change `pc = pc + 1;` to come *after* the execute part.
   What goes wrong, and why does the real LMC increment during fetch?
2. Change the program so it subtracts instead of adds. Which instruction number do you need?
3. Remove `HLT` (the `0` at the end). What does the trace print now?

## Exercises

Implement the full machine in `exercises/lmc.c` (all 10 instructions, error
handling, and a `run` loop with a step limit), then `make check`. The tests run
four real LMC programs: add, countdown, max of two, and an `if` using `BRZ`.

## Common mistakes

- Incrementing the program counter in execute instead of fetch, so branches land one too far.
- Using `instruction % 10` instead of `% 100` for the address.
- `BRP` branches when acc **>= 0**, including zero.
- Forgetting that 901 and 902 share opcode 9; the address part tells them apart.

## Exam practice

See [QUESTIONS.md](QUESTIONS.md).

## Go further

Try the online LMC simulator from the University of Minnesota or 101computing.net,
then write a program that multiplies two numbers using a loop.
