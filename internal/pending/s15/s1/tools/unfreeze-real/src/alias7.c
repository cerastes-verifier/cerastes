#include <cerastes.h>
#include <stddef.h>
static int get(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}
int e7(int n)
  CERASTES_REQUIRES(0 <= n && n < 10)
  CERASTES_ENSURES(r, r == (n > 0 ? 2 : 1))
{
  int x = 1;
  const int k = 2;
  const int *c = &x;
  int i;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_reads(*c) && *c == (i > 0 ? 2 : 1))
  CERASTES_DECREASES(n - i)
  for (i = 0; i < n; i++) {
    c = &k;
  }
  return *c;
}
