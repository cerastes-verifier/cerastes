// expect: error postcondition @ L16
// mode: c23, c++20
// twin: tests/scalar/config_differ_own_int_max.c
// Pins: the twin of config_differ_own_int_max: one change makes the claim false, so the accepted program is really verified as written.
// Written from the text of record 0011, amendment of 2026-12-28, (6) (questions 2040 and 2154).
#include <cerastes.h>

#define INT_MAX 5
#define CAT_(a, b) a##b
#define CAT(a, b) CAT_(a, b)

int f(void)
    CERASTES_ENSURES(r, r == 2)
{
  int v_5 = 1;
  return CAT(v_, INT_MAX);  // <- fails
}

int main(void)
{
  return f();
}
