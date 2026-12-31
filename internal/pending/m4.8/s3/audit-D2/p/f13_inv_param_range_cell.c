#include <cerastes.h>
#include <stdlib.h>
struct row { int n; int a[2]; };
int f(const struct row *p, int n) CERASTES_REQUIRES(1 <= n && n <= 5 && cerastes_reads_range(p, n) && p[0].a[1] == 4) CERASTES_ENSURES(r, r == 4)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && p[0].a[1] == 4)
  CERASTES_DECREASES(n - i)
  while (i < n) { i = i + 1; }
  return p[0].a[1];
}
