#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
const int *peek(void)
    CERASTES_ENSURES(q, q != NULL && cerastes_reads(*q));
int f(int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
    CERASTES_ENSURES(res, res == 0)
{
  const int *r = peek();
  int x = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_owns(*r))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    x = *r;
    i++;
  }
  CERASTES_CHECK(x == 0);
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
