// expect: rejected cerastes-unsupported_declaration @ L10
// twin: tests/memory/compiler_knows_near.cpp
// Pins: 0076 item 8, question 839: C linkage gives the function the symbol `toupper`, which the compilers know as having no
// effect: g++ and clang++ drop the call whose result is not used, so `g` stays 0 and the binary returns 1, while the check was
// verified.
#include <cerastes.h>

static int g = 0;

extern "C" int toupper(int x)  // <- here
    CERASTES_REQUIRES(cerastes_owns(g))
    CERASTES_ENSURES(cerastes_owns(g) && g == 1)
{
  g = 1;
  return x;
}

int main()
{
  g = 0;
  (void)toupper(65);
  CERASTES_CHECK(g == 1);
  return g == 1 ? 0 : 1;
}
