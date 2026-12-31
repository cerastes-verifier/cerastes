// expect: error postcondition @ L14
// mode: c23
// c-only: `_Bool` is C's keyword
// twin: tests/scalar/config_differ_bool_keyword.c
// Pins: the twin of config_differ_bool_keyword: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>

int f(int x)
    CERASTES_REQUIRES(x == 1)
    CERASTES_ENSURES(r, r == 0)
{
  _Bool b = x;
  return b;  // <- fails
}

int main(void)
{
  return 0;
}
