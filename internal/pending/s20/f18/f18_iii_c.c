// F18 (iii-c): a pointer local that the loop reassigns between two targets, then *pk.
#include <cerastes.h>
int f(int *p, int *q)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_reads(*q))
    CERASTES_ENSURES(r, cerastes_reads(*p) && cerastes_reads(*q))
{
  int *pk = p;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3 && (pk == p || pk == q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    int s = *pk;
    s = s - s;
    pk = q;
    i++;
  }
  int t = *pk;
  return t - t;
}
