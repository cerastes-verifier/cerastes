// expect: error check @ L20
// mode: c23, c++20
// twin: tests/memory/const_obj_local_lend_twice.c
// Pins: one frozen cell lent twice reads the same value twice
// Pre-registered from record 0078 item 2 (Part L), before any run
#include <cerastes.h>
#include <stddef.h>

static int sum2(const int *p, const int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q) && 0 <= *p && *p <= 100 && 0 <= *q && *q <= 100)
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q) && r == *p + *q)
{
  return *p + *q;
}

int use(void)
{
  const int k = 7;
  int u = sum2(&k, &k);
  CERASTES_CHECK(u == 15);  // <- here
  return u;
}
