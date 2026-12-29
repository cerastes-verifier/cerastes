// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/scalar/config_differ_paste_listed_argument.c
// Pins: the twin of config_differ_paste_listed_argument: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <limits.h>

#define DECL(num, val) int var_##num = val;

int f(void)
    CERASTES_ENSURES(r, r == INT_MAX)
{
  DECL(1, INT_MAX - 1)
  return var_1;  // <- fails
}

int main(void)
{
  return 0;
}
