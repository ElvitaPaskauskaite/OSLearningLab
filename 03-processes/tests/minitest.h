/*
 * minitest.h - a tiny test helper used by every chapter's tests.
 * CHECK(condition, hint)        fails if condition is false
 * CHECK_INT(got, want, hint)    fails if two whole numbers differ
 * return MT_SUMMARY("name");    prints PASS/FAIL and returns 0 or 1
 */
#ifndef MINITEST_H
#define MINITEST_H
#include <stdio.h>

static int mt_fails = 0;
static int mt_checks = 0;

#define CHECK(cond, hint) do { \
    mt_checks++; \
    if (!(cond)) { \
        mt_fails++; \
        printf("  [FAIL] %s\n         hint: %s\n", #cond, hint); \
    } \
} while (0)

#define CHECK_INT(got, want, hint) do { \
    long mt_g = (long)(got), mt_w = (long)(want); \
    mt_checks++; \
    if (mt_g != mt_w) { \
        mt_fails++; \
        printf("  [FAIL] %s: expected %ld, got %ld\n         hint: %s\n", #got, mt_w, mt_g, hint); \
    } \
} while (0)

#define MT_SUMMARY(name) \
    (printf("%s %s (%d/%d checks passed)\n", mt_fails ? "[FAIL]" : "[PASS]", \
            name, mt_checks - mt_fails, mt_checks), mt_fails ? 1 : 0)

#endif
