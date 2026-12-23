// expect: error check @ L17
// mode: c23, c++20
// twin: tests/memory/static_local_ext_read_only.c
// Pins: record 0076 item 8: a wrong value of the read-only array after the call is reported (a write atom on read-only storage would make the call's contract infeasible and the `check` vacuous)
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

int g(int i)
    CERASTES_REQUIRES(0 <= i && i < 2)
{
  static const int t[2] = {1, 2};
  static int n = 0;
  n = i;
  fire();
  CERASTES_CHECK(t[0] == 2);  // <- here
  return n < t[i];
}
