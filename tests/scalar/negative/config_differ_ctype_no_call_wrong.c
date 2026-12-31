// expect: error postcondition @ L14
// mode: c23, c++20
// twin: tests/scalar/config_differ_ctype_no_call.c
// Pins: the twin of config_differ_ctype_no_call: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <ctype.h>

int f(int x)
    CERASTES_REQUIRES(x == 1)
    CERASTES_ENSURES(r, r == 2)
{
  int toupper = x;
  return toupper;  // <- fails
}

int main(void)
{
  return 0;
}
