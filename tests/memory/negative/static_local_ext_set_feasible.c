// expect: error check @ L27
// mode: c23, c++20
// twin: tests/memory/static_local_ext_set.c
// Pins: record 0076 item 8: the state after the declared-only function is possible (the atom twice would make it vacuous): a false `check` is reported
#include <cerastes.h>

void fire(void)
    CERASTES_ENSURES(true);

static int count(int x)
{
  static int n = 0;
  n = x;
  return n;
}

int first(int x)
{
  return count(x);
}

int second(int x)
    CERASTES_REQUIRES(0 <= x)
{
  int a = count(x);
  fire();
  CERASTES_CHECK(x == 0);  // <- here
  return a;
}
