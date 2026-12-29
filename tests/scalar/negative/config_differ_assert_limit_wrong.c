// expect: error postcondition @ L15
// mode: c23, c++20
// twin: tests/scalar/config_differ_assert_limit.c
// Pins: the twin of config_differ_assert_limit: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <assert.h>
#include <limits.h>

int f(int x)
    CERASTES_REQUIRES(0 <= x && x < 100)
    CERASTES_ENSURES(r, r == x + 1)
{
  assert(x < INT_MAX);
  return x;  // <- fails
}

int main(void)
{
  return f(0);
}
