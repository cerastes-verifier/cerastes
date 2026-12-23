// expect: error precondition @ L18
// twin: tests/memory/contract_each_declarator.cpp
// Mutation of the twin: `g = 1` instead of `g = 2` before the call of `bb`, the second declarator: its own `requires` (`::g > 1`) fails, `aa`'s would hold.
// Pins: decision 0007, amendment (2026-12-23, M5b): a later declarator keeps the contract written behind its own parameter list.
#include <cerastes.h>

int g;

void aa() CERASTES_REQUIRES(cerastes::owns(::g) && ::g > 0) CERASTES_ENSURES(cerastes::owns(::g));
void aa() CERASTES_REQUIRES(cerastes::owns(::g) && ::g > 0) CERASTES_ENSURES(cerastes::owns(::g)),
     bb() CERASTES_REQUIRES(cerastes::owns(::g) && ::g > 1) CERASTES_ENSURES(cerastes::owns(::g) && ::g == 5);

void caller() CERASTES_REQUIRES(cerastes::owns(::g)) CERASTES_ENSURES(cerastes::owns(::g))
{
  g = 1;
  aa();
  g = 1;
  bb();  // <- here
  CERASTES_CHECK(g == 5);
}
