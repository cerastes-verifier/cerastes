// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: M4.5e1f item 3, a guarded atom: a callee's `n == 0 || reads_range(p, n)` is lent after a callee kept part of slot 1's share, twice
// Pre-registered from the M4.5e1f plan section 3 (record 0081) before the code
#include <cerastes.h>
#include <stddef.h>

int peek_g(const int *p, int n)
    CERASTES_REQUIRES(n == 0 || cerastes_reads_range(p, n))
    CERASTES_ENSURES(r, n == 0 || cerastes_reads_range(p, n))
{
  if (n > 0) {
    return p[0];
  }
  return 0;
}

// keeps a share of its cell and gives the liveness cell back
void keep_slot(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(cerastes_live(x))
{
  (void)x;
}

void borrowed(const int *p, int n)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2)
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  (void)peek_g(p, n);
}

void owned(int *p, int n)
    CERASTES_REQUIRES(cerastes_owns_range(p, n) && n > 2)
{
  keep_slot(&p[1]);
  keep_slot(&p[1]);
  (void)peek_g(p, n);
}
