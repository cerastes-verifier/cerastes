// expect: error precondition @ L20
// mode: c23, c++20
// twin: tests/memory/contract_leading_all_declared.c
// Mutation of the twin: `g = 0` instead of `g = 2` before the call of `bb`, the second function of the list with the leading contract: its
// `requires` (`g > 0`) fails.
// Pins: decision 0007, amendment (2026-12-23, M5b): a leading contract that every function of the list has already leaves each of them its contract.
#include <cerastes.h>

int g;

void aa(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0);
void bb(void) CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0);
CERASTES_REQUIRES(cerastes_owns(g) && g > 0) CERASTES_ENSURES(cerastes_owns(g) && g > 0) void aa(void), bb(void);

void caller(void) CERASTES_REQUIRES(cerastes_owns(g)) CERASTES_ENSURES(cerastes_owns(g))
{
  g = 1;
  aa();
  g = 0;
  bb();  // <- here
  CERASTES_CHECK(g > 0);
}
