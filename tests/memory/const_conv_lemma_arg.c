// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0078 item 3: a cast that drops `const` in a lemma's contract, over a frozen local
// Pre-registered from record 0078 item 3 and Audit C2 (S1, its probe d07, with a true postcondition), before this file was first run
#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE int get(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  return *p;
}

CERASTES_LEMMA(void same(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p) && get((int *)p) == *p)
{
})

int f(void)
{
  const int k = 3;
  const int *q = &k;
  CERASTES_GHOST(same(q));
  CERASTES_CHECK(k == 3);
  return *q;
}
