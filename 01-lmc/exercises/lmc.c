/*
 * Chapter 01 exercise: build the full Little Man Computer.
 * Fill in lmc_step and lmc_run, then run:   make check
 * The instruction table is in include/lmc.h.
 */
#include <string.h>
#include "lmc.h"

void lmc_load(struct lmc *m, const int *program, int len,
              const int *inputs, int n_inputs) {
    memset(m, 0, sizeof *m);
    for (int i = 0; i < len && i < LMC_MEM; i++) m->mem[i] = program[i];
    for (int i = 0; i < n_inputs && i < LMC_IO; i++) m->inputs[i] = inputs[i];
    m->n_inputs = n_inputs;
}

int lmc_step(struct lmc *m) {
    /* TODO 1 - FETCH: read m->mem[m->pc]; set m->ir (hundreds digit) and
     *          m->ar (last two digits); then increment m->pc.
     * TODO 2 - EXECUTE: a switch on m->ir. Remember opcode 9 uses ar to
     *          tell INP (01) from OUT (02), and opcode 0 means HLT
     *          (set m->halted and return 1).
     * Return -1 for an unknown opcode or INP when no input is left. */
    (void)m;
    return -1;
}

int lmc_run(struct lmc *m, int max_steps) {
    /* TODO 3: loop calling lmc_step, counting steps.
     *         Stop with the count when it returns 1,
     *         or return -1 on an error or when max_steps is reached. */
    (void)m; (void)max_steps;
    return -1;
}
