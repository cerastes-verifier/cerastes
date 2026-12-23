#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(const int *q, int *o, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_reads(*q) && cerastes_owns(*o) && *q == 3)
    CERASTES_ENSURES(res, cerastes_reads(*q) && cerastes_owns(*o) && *o == 3)
{
  const int *r = q;
  int *t = o;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && (i == 0 || *t == 3))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *t = *r;
    i++;
  }
  CERASTES_CHECK(*r == 3);
  return 0;
}

int g(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  free(p);
  return 0;
}
