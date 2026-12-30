// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: record 0086 item 1, as built (question 2231): two calls of one expression lend one cell to a callee that keeps its share; both calls' rows stand before the first call, so the second call's amount is not named but evaluated at the call, after the first took its share, and the cell can still be read (with the second amount bound early the caller that holds it for reading would have nothing left: `permission`)
#include <cerastes.h>
#include <stddef.h>

int keep(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));

int twice_read(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
{
  int r = keep(p) == keep(p);
  int x = *p;
  return r + (x == 0);
}

int twice_owned(int *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
{
  *p = 1;
  int r = keep(p) == keep(p);
  CERASTES_CHECK(*p == 1);
  return r + *p;
}
