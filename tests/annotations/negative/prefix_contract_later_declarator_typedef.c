// expect: rejected attr_redeclaration_mismatch @ L16
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/contract_leading_all_declared.c
// Mutation of the twin: the list declares the two functions through a typedef of the function type, and `bb`'s earlier declaration has only
// `ensures(1)`; the caller sets `g = 0`.
// Pins: decision 0007, amendment (2026-12-23, M5b), question 1010.  `bb` gets the leading contract, which its earlier declaration does not have: EDG's
// #3607 (`attr_redeclaration_mismatch`) at the list, not the position rule.  Before the fork fix `bb` lost the leading contract without a diagnostic and this file was reported as
// verified (C23 and C++20).
#include <cerastes.h>
int g;
typedef void fn_t(void);

void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0);
void bb(void) CERASTES_ENSURES(1);
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0) fn_t aa, bb;  // <- here

void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 0;
  bb();
}
