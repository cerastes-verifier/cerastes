// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 1: keeping calls on two slots, neither the first, which end at different shares (a half and a quarter): the least is the smaller
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

int peek(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 0)
    CERASTES_ENSURES(r, cerastes_reads_range(p, n) && r == p[0])
{
  (void)n;
  return p[0];
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void two_keeps(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2)
{
  keep_slot(&p[1]);
  keep_slot(&p[2]);
  keep_slot(&p[2]);
  int r = peek(p, n);
  CERASTES_CHECK(r == p[0]);
  (void)r;
}
