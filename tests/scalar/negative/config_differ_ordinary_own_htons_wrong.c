// expect: error postcondition @ L18
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_own_htons.c
// Pins: the twin of config_differ_ordinary_own_htons: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>

static unsigned short htons(unsigned short x)
    CERASTES_REQUIRES(x < 256)
    CERASTES_ENSURES(r, r == x * 256)
{
  return (unsigned short)(x * 256);
}

int main(void)
    CERASTES_ENSURES(r, r == 1)
{
  return htons(1);  // <- fails
}
