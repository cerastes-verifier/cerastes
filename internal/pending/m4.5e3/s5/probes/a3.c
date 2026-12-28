#include <cerastes.h>
#include <stddef.h>
struct stack { int top; int items[4]; int lo; };
CERASTES_PURE bool nonneg(int i, const int *a, int n) { return !(0 <= i && i < n) || a[i] >= 0; }
CERASTES_PURE bool between(int i, const int *a, int lo, int hi) { return !(lo <= i && i < hi) || a[i] >= 0; }
void ptreq(const int *a, const int *n, const int *m)
    CERASTES_REQUIRES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_reads(*m) && *n == 0 && *m == 0 && cerastes_forall(nonneg, a, n == m ? *n : *m))
    CERASTES_ENSURES(cerastes_reads_range(a, 4) && cerastes_reads(*n) && cerastes_reads(*m) && cerastes_forall(nonneg, a, n == m ? *n : 0))
{
  CERASTES_CHECK(cerastes_forall(nonneg, a, n == m ? *n : *m));
  int i = 0;
  CERASTES_INVARIANT(cerastes_forall(nonneg, a, n == m ? *n : *m))
  CERASTES_DECREASES(2 - i)
  while (i < 2) { i = i + 1; }
}
