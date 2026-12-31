// expect: error postcondition @ L16
// mode: c23, c++20; platform: linux
// twin: tests/scalar/config_differ_ordinary_nls_guard.c
// Pins: the twin of config_differ_ordinary_nls_guard: the claim is false, so the accepted program is really verified as written.
// Written from Audit X6's report on record 0011 (6), before instance H's build was run on it.
#include <cerastes.h>
#include <libintl.h>

#ifndef _
#define _(s) gettext(s)
#endif

int main(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 1;  // <- fails
}
