// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/scalar/config_differ_ordinary_ctype_wrapper.c
// Pins: the twin of config_differ_ordinary_ctype_wrapper: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <ctype.h>

#ifndef TOLOWER
#define TOLOWER(c) tolower((unsigned char)(c))
#endif

int main(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 1;  // <- fails
}
