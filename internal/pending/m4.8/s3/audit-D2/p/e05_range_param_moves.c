#include <cerastes.h>
#include <stdlib.h>
int sum(const int *p, int n) CERASTES_REQUIRES(0 <= n && n <= 10 && cerastes_reads_range(p, n + 1)) CERASTES_ENSURES(r, r >= 0)
{
  int c = 0;
  int i = 0;
  p = &p[1];
  CERASTES_INVARIANT(0 <= i && i <= n && 0 <= c && c <= i)
  CERASTES_DECREASES(n - i)
  while (i < n) { if (p[i] == 0) { c = c + 1; } i = i + 1; }
  return c;
}
