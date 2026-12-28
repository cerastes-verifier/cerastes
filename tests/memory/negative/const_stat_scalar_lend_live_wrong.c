// expect: error check @ L32
// twin: tests/memory/const_stat_scalar_lend_live.c
// mode: c23, c++20
// Pins: a holder of a `const` scalar lends the liveness of its own parameter to a `cerastes_live` callee: the split against the held block's liveness
#include <cerastes.h>
#include <stddef.h>

static const int KS = 1;

static int touch(const int *p)
    CERASTES_REQUIRES(cerastes_live(p))
    CERASTES_ENSURES(r, cerastes_live(p) && r == 0)
{
  return p == NULL;
}

int holder(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == 1)
{
  const int *k = &KS;
  int v = *k;
  int w = touch(p);
  CERASTES_CHECK(w == 0);
  return w == 0 ? v : 0;
}

int main(void)
{
  int lo = 7;
  int r = holder(&lo);
  CERASTES_CHECK(r == 2);  // <- here
  return r - 1;
}
