// expect: rejected cerastes-contract_not_after_parameters @ L14
// expect: rejected cerastes-contract_not_after_parameters @ L14
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/contract_leading_all_declared.c
// Mutation of the twin: `bb` is not declared before the list and is defined in the file with no clause of its own; the caller sets `g = 0`.  Two
// errors, the leading `requires` and `ensures`.
// Pins: decision 0007, amendment (2026-12-23, M5b), question 1010.  A function with a body is not asked for a contract, so no clause of its own
// was needed: before the fork fix `bb`'s body was checked against no contract and `caller` called it against the written `requires(g > 0)`, and
// this file was reported as verified (C23 and C++20).
#include <cerastes.h>
int g;
void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0);
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0) void aa(void), bb(void);  // <- here
void bb(void)
{
}

void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 0;
  bb();
  CERASTES_CHECK(g == 0);
}
