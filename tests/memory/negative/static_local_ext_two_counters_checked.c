// expect: error check @ L35
// mode: c23, c++20
// twin: tests/memory/static_local_ext_two_counters.c
// Pins: record 0076 item 8: the value written through the result is the one read back
#include <cerastes.h>
#include <stddef.h>

int* get(void)
    CERASTES_ENSURES(r, r != NULL && cerastes_owns(*r));

int c1(void)
{
  static int n = 0;
  if (n < 100)
  {
    ++n;
  }
  return n;
}

int c2(void)
{
  static int m = 0;
  if (m < 100)
  {
    ++m;
  }
  return m;
}

int use(void)
{
  int* p = get();
  *p = 1;
  CERASTES_CHECK(*p == 2);  // <- here
  return *p < 0;
}
