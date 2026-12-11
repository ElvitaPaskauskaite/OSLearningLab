# 01 - Exam-style practice questions

**1.** The program counter holds 12. Mailbox 12 holds `315`, mailbox 15 holds 20 and the
accumulator holds 7. Walk through the fetch, decode and execute steps for this instruction,
giving the program counter, instruction register, address register, accumulator and
mailbox 15 after each step.

<details><summary>Answer</summary>

- **Fetch:** 315 is read from mailbox 12. Instruction register = 3, address register = 15,
  program counter = 13.
- **Decode:** opcode 3 is STA, store the accumulator at address 15.
- **Execute:** mailbox 15 = 7 (the old 20 is overwritten). The accumulator stays 7 and the
  program counter stays 13, ready for the next fetch.
</details>

**2.** Trace this program for inputs 6 then 2 and give its output.

```
00 INP
01 STA 20
02 INP
03 STA 21
04 LDA 20
05 SUB 21
06 OUT
07 HLT
```

<details><summary>Answer</summary>

INP acc=6; STA mem[20]=6; INP acc=2; STA mem[21]=2; LDA acc=6; SUB acc=4; OUT prints 4; HLT.
Output: **4**. It outputs the first number minus the second.
</details>

**3.** Why is the program counter incremented during fetch rather than after execute?

<details><summary>Answer</summary>

So a branch instruction can simply overwrite it with the target address. If it were
incremented after execute, every taken branch would land one mailbox too far, unless the
branch was special-cased.
</details>
