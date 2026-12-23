// expect: rejected cerastes-contract_not_after_parameters @ L11
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/contract_each_declarator.c
// Mutation of the twin: a leading `decreases` alone, the same as `aa`'s earlier one; `bb` has only an `ensures` behind its parameter list.
// Pins: decision 0007, amendment (2026-12-23, M5b), question 1010: `decreases` is a contract that redeclarations must repeat too.  Before the
// fork fix `bb` lost the measure without a diagnostic and this file was reported as verified (C23 and C++20).
#include <cerastes.h>

void aa(void) CERASTES_DECREASES(1);
CERASTES_DECREASES(1) void aa(void), bb(void) CERASTES_ENSURES(0 == 0);  // <- here

void caller(void)
{
  bb();
}
