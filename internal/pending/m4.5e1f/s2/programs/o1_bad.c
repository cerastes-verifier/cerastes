#include "k.h"
int f(const int *p, int n, int *q, int m, const char *c)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000 && cerastes_owns_range(q, m) && m > 2 && m < 1000 && cerastes_reads(*c))
    CERASTES_ENSURES(r, cerastes_owns_range(q, m))
{
  int a = p[2];
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && a == p[2]) CERASTES_DECREASES(n - i) while (i < n) {
    if (i < m) { q[i] = p[i]; }
    if (p[i] == 7) { s = 1; }
    i++;
  }
  CERASTES_CHECK(a != p[2]); // <- false
  return s;
}
