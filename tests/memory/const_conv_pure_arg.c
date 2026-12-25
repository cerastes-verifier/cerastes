// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: a cast that drops `const` as the argument of a `pure` function, over a frozen local
// Pre-registered from record 0078 item 3 and Audit C2 (S1, its probe a01), before this file was first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int get(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

int f(void)
{
  const int x = 5;
  const int *q = &x;
  CERASTES_CHECK(get((int *)q) == 5);
  return *q;
}
