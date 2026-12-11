#include "minitest.h"
#include "lmc.h"

int main(void) {
    struct lmc m;

    /* 1. Add two numbers: INP, STA 99, INP, ADD 99, OUT, HLT */
    int add[] = {901, 399, 901, 199, 902, 0};
    int in1[] = {3, 4};
    lmc_load(&m, add, 6, in1, 2);
    CHECK_INT(lmc_step(&m), 0, "first step (INP) should return 0");
    CHECK_INT(m.acc, 3, "INP (901) loads the next input into acc");
    CHECK_INT(m.pc, 1, "FETCH must add 1 to pc");
    lmc_load(&m, add, 6, in1, 2);
    CHECK_INT(lmc_run(&m, 100), 6, "6 instructions run, including HLT");
    CHECK_INT(m.n_outputs, 1, "OUT (902) appends acc to outputs");
    CHECK_INT(m.outputs[0], 7, "3 + 4: check ADD uses mem[ar]");
    CHECK(m.halted, "HLT (000) must set halted");

    /* 2. Countdown: INP, OUT, SUB 7, BRP 1, HLT ... mem[7] = 1 */
    int countdown[] = {901, 902, 207, 801, 0, 0, 0, 1};
    int in2[] = {3};
    lmc_load(&m, countdown, 8, in2, 1);
    lmc_run(&m, 100);
    CHECK_INT(m.n_outputs, 4, "outputs 3 2 1 0: BRP branches while acc >= 0");
    CHECK_INT(m.outputs[3], 0, "the last output is 0");

    /* 3. Max of two: stores at 20 and 21, SUB, BRP, LDA, BRA */
    int maxprog[] = {901, 320, 901, 321, 220, 808, 520, 609, 521, 902, 0};
    int pairs[3][2] = {{5, 9}, {9, 5}, {4, 4}};
    int want[3] = {9, 9, 4};
    for (int i = 0; i < 3; i++) {
        lmc_load(&m, maxprog, 11, pairs[i], 2);
        lmc_run(&m, 100);
        CHECK_INT(m.outputs[0], want[i], "check STA, LDA, SUB, BRA and BRP");
    }

    /* 4. BRZ: output 1 if the input is zero, else output the input */
    int brz[] = {901, 704, 902, 0, 506, 902, 1};
    int zero[] = {0}, seven[] = {7};
    lmc_load(&m, brz, 7, zero, 1);
    lmc_run(&m, 100);
    CHECK_INT(m.outputs[0], 1, "BRZ branches only when acc == 0");
    lmc_load(&m, brz, 7, seven, 1);
    lmc_run(&m, 100);
    CHECK_INT(m.outputs[0], 7, "BRZ must NOT branch when acc != 0");

    /* 5. Errors */
    int bad[] = {450};
    lmc_load(&m, bad, 1, 0, 0);
    CHECK_INT(lmc_step(&m), -1, "opcode 4 does not exist: return -1");
    int noinput[] = {901, 0};
    lmc_load(&m, noinput, 2, 0, 0);
    CHECK_INT(lmc_run(&m, 100), -1, "INP with no input left is an error");
    int forever[] = {600};
    lmc_load(&m, forever, 1, 0, 0);
    CHECK_INT(lmc_run(&m, 50), -1, "stop and return -1 after max_steps");

    return MT_SUMMARY("01 lmc");
}
