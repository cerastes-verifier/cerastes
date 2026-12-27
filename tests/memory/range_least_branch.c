// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 2: the keeping call stands in one branch only, and the lend after the join still takes the least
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

void one_branch(const int *p, int n, int c)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 1)
{
  if (c != 0) {
    keep_slot(&p[1]);
    keep_slot(&p[1]);
  }
  int r = peek(p, n);
  CERASTES_CHECK(r == p[0]);
  (void)r;
}
