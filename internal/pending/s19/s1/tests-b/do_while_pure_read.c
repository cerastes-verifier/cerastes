// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 9: a `pure` application in the invariant of a `do ... while (0)` whose pointer is live
// Pre-registered from record 0086 (S19 Part B), before its code
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int value_of(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

int f(void)
    CERASTES_ENSURES(r, r == 0)
{
  int x = 0;
  int *p = &x;
  {
    *p = 1;
  }
  CERASTES_INVARIANT(value_of(p) == 1)
  do {
  } while (0);
  return x - 1;
}
