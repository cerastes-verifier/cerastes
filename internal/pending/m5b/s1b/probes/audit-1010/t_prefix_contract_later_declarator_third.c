// expect: rejected cerastes-contract_not_after_parameters @ L16
// expect: rejected cerastes-contract_not_after_parameters @ L16
// expect: native-ok
// mode: c23, c++20
// twin: tests/memory/contract_each_declarator.c
// Mutation of the twin: a declaration of three functions with a leading contract, the first two declared before with that contract, the third not.
// The two errors (`requires`, `ensures`) come from `cc` alone: `aa` and `bb` have the contract already, so EDG takes it off the list at each.
// Pins: decision 0007, amendment (2026-12-23, M5b), question 1010: the attribute belongs to every declarator, not only to the next one, and a
// declarator declared before that is not the first loses nothing either.  Before the fork fix this file was reported as verified (C23 and C++20).
#include <cerastes.h>

int g;

void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
void bb(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g));
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g)) void aa(void), bb(void), cc(void) CERASTES_ENSURES(1);  // <- here

void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 0;
  cc();
}
