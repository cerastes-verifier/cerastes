// expect: rejected cerastes-contract_not_after_parameters @ L15
// expect: rejected cerastes-contract_not_after_parameters @ L15
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/contract_each_declarator.c
// Mutation of the twin: the contract of the declaration of two functions is written in front of it, the same as `aa`'s earlier one; `bb` has only
// `ensures(1)` behind its parameter list.  Two errors, the leading `requires` and `ensures`.
// Pins: decision 0007, amendment (2026-12-23, M5b), question 1010.  Unsound before the fork fix 76cfd06573: `aa` kept its contract, `bb` lost the
// leading one without a diagnostic, and this file was reported as verified (C23 and C++20), with `caller` passing `g == 0` to `bb`.
#include <cerastes.h>

int g;

void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) void aa(void), bb(void) CERASTES_ENSURES(1);  // <- here

void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 0;
  bb();
}
