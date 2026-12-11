/*
 * lmc_trace.c
 * Shows: the fetch-decode-execute cycle, one step at a time.
 * This mini simulator only knows 6 instructions (INP, STA, ADD, SUB, OUT,
 * HLT): enough for this program and "Break it". The exercise builds the full one.
 * Run:   make run EX=lmc_trace
 *        make run EX=lmc_trace ARGS="10 32"     (your own two inputs)
 */
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    /* Program: read two numbers, add them, output the sum.
     *   00 INP        01 STA 99     02 INP
     *   03 ADD 99     04 OUT        05 HLT                         */
    int mem[100] = {901, 399, 901, 199, 902, 0};
    int inputs[2] = {3, 4};
    if (argc == 3) { inputs[0] = atoi(argv[1]); inputs[1] = atoi(argv[2]); }
    int in_pos = 0;

    int acc = 0, pc = 0;
    const char *names[10] = {"HLT", "ADD", "SUB", "STA", "???",
                             "LDA", "BRA", "BRZ", "BRP", "I/O"};

    printf("step  pc  fetched  decoded      acc after\n");
    for (int step = 1; ; step++) {
        /* FETCH: copy the instruction at pc, then move pc on */
        int instruction = mem[pc];
        int this_pc = pc;
        pc = pc + 1;

        /* DECODE: split into opcode (hundreds digit) and address */
        int ir = instruction / 100;
        int ar = instruction % 100;

        /* EXECUTE */
        if (ir == 0) {
            printf("%4d  %02d   %03d     HLT\n", step, this_pc, instruction);
            break;
        } else if (ir == 1) {
            acc = acc + mem[ar];
        } else if (ir == 2) {
            acc = acc - mem[ar];
        } else if (ir == 3) {
            mem[ar] = acc;
        } else if (instruction == 901) {
            acc = inputs[in_pos++];
        } else if (instruction == 902) {
            printf("      OUTPUT: %d\n", acc);
        }
        printf("%4d  %02d   %03d     %s %02d      %d\n",
               step, this_pc, instruction, names[ir], ar, acc);
    }
    return 0;
}
