/*
 * Chapter 01 worked solution: the full Little Man Computer.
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
    if (m->halted) return 1;
    if (m->pc < 0 || m->pc >= LMC_MEM) return -1;

    /* FETCH: get the instruction and move the program counter on */
    int instruction = m->mem[m->pc];
    m->pc++;

    /* DECODE */
    m->ir = instruction / 100;
    m->ar = instruction % 100;

    /* EXECUTE */
    switch (m->ir) {
    case 0: m->halted = 1;                    return 1;   /* HLT */
    case 1: m->acc += m->mem[m->ar];          break;      /* ADD */
    case 2: m->acc -= m->mem[m->ar];          break;      /* SUB */
    case 3: m->mem[m->ar] = m->acc;           break;      /* STA */
    case 5: m->acc = m->mem[m->ar];           break;      /* LDA */
    case 6: m->pc = m->ar;                    break;      /* BRA */
    case 7: if (m->acc == 0) m->pc = m->ar;   break;      /* BRZ */
    case 8: if (m->acc >= 0) m->pc = m->ar;   break;      /* BRP */
    case 9:
        if (m->ar == 1) {                                 /* INP */
            if (m->in_pos >= m->n_inputs) return -1;
            m->acc = m->inputs[m->in_pos++];
        } else if (m->ar == 2) {                          /* OUT */
            if (m->n_outputs < LMC_IO) m->outputs[m->n_outputs++] = m->acc;
        } else {
            return -1;
        }
        break;
    default:
        return -1;                                        /* e.g. 4xx */
    }
    return 0;
}

int lmc_run(struct lmc *m, int max_steps) {
    for (int steps = 1; steps <= max_steps; steps++) {
        int r = lmc_step(m);
        if (r == 1) return steps;
        if (r == -1) return -1;
    }
    return -1;   /* ran out of steps: probably an infinite loop */
}
