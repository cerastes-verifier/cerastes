#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

struct S { int n; int a[4]; };
static const struct S C = {4, {5, 6, 7, 8}};
int main(void)
{
  int *m = (int *)malloc(sizeof(int)); free(m);
  const struct S *p = &C;
  int i = 0; int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { t = p->a[i]; t = p->n; CERASTES_CHECK(i == 77); i++; }
  CERASTES_CHECK(i == 78);
  return t - t;
}
