#ifndef LMC_H
#define LMC_H

/*
 * The Little Man Computer (LMC).
 * 100 mailboxes (memory), each holding a 3-digit number: an instruction or data.
 * An instruction is  OAA  where O = opcode, AA = address.
 *
 *   1xx ADD  acc = acc + mem[xx]        5xx LDA  acc = mem[xx]
 *   2xx SUB  acc = acc - mem[xx]        6xx BRA  pc = xx (always)
 *   3xx STA  mem[xx] = acc              7xx BRZ  pc = xx if acc == 0
 *   901 INP  acc = next input           8xx BRP  pc = xx if acc >= 0
 *   902 OUT  append acc to outputs      000 HLT  stop
 */

#define LMC_MEM 100
#define LMC_IO  32

struct lmc {
    int mem[LMC_MEM];
    int acc;    /* accumulator: the one working register            */
    int pc;     /* program counter: address of the NEXT instruction */
    int ir;     /* instruction register: opcode of current instr.    */
    int ar;     /* address register: address part of current instr.  */

    int inputs[LMC_IO];  int n_inputs;  int in_pos;
    int outputs[LMC_IO]; int n_outputs;
    int halted;
};

/* Reset the machine, copy the program into memory from address 0, and
 * queue up the inputs. (Already written for you.) */
void lmc_load(struct lmc *m, const int *program, int len,
              const int *inputs, int n_inputs);

/* Run ONE fetch-decode-execute cycle.
 *   FETCH:   read mem[pc] into ir (opcode) and ar (address); pc = pc + 1
 *   EXECUTE: do what the opcode says (see table above)
 * Returns 0 if the machine should keep going, 1 if it just halted,
 * -1 on an error (unknown opcode, or INP with no input left). */
int lmc_step(struct lmc *m);

/* Call lmc_step until the machine halts.
 * Returns the number of instructions executed (including the HLT),
 * or -1 on an error or if max_steps is reached without halting. */
int lmc_run(struct lmc *m, int max_steps);

#endif
