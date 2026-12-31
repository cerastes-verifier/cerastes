#include <cerastes.h>
#include <stddef.h>

CERASTES_PURE bool all_set(int i, int **a, int n)
{
  return !(0 <= i && i < n) || a[i] != NULL;
}

void set2(int **p, int *x, int *y)
    CERASTES_REQUIRES(cerastes_owns_range(p, 2) && cerastes_reads(*x) && cerastes_reads(*y))
    CERASTES_ENSURES(cerastes_owns_range(p, 2) && cerastes_reads(*x) && cerastes_reads(*y) && cerastes_forall(all_set, p, 2))
{
  p[0] = x;
  p[1] = y;
}
