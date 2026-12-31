// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/scalar/config_differ_paste_max_of_limits.c
// Pins: the twin of config_differ_paste_max_of_limits: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>
#include <limits.h>
#include <stdint.h>

#define MAX(a, b) ((a) > (b) ? (a) : (b))

long long largest(void)
    CERASTES_ENSURES(r, r == INT64_MAX)
{
  long long widest = MAX(INT32_MAX, INT_MAX);
  return widest;  // <- fails
}

int main(void)
{
  return 0;
}
