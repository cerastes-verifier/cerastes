#include "k.h"
int fz(const int *p, int n, const int *q)
    CERASTES_REQUIRES(cerastes_reads_range(p, n) && n > 2 && n < 1000 && cerastes_reads(*q))
{
  int a = p[2];
  int b = *q;
  int s = 0;
  int i = 0;
  keep_slot(&p[1]);
  CERASTES_INVARIANT(0 <= i && i <= n && a == p[2] && b == *q) CERASTES_DECREASES(n - i) while (i < n) {
    if (p[i] == *q) { s = 1; }
    i++;
  }
  CERASTES_CHECK(a == p[2] && b != *q); // <- false
  return s;
}
