// expect: error postcondition @ L11
// mode: c23, c++20
// twin: tests/memory/const_stat_scalar_local_name.c
// Pins: the folded value of a `static const` local: the function claims 10
#include <cerastes.h>

int get(void)
    CERASTES_ENSURES(r, r == 10)
{
  static const int k = 9;
  return k;  // <- here
}
