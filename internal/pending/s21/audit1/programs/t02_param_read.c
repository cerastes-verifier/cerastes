#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

struct S { const int *d; int n; };
int f(const struct S *s)
    CERASTES_REQUIRES(cerastes_reads(*s) && cerastes_reads(*s->d))
    CERASTES_ENSURES(cerastes_reads(*s) && cerastes_reads(*s->d))
{
  int *m = (int *)malloc(sizeof(int)); free(m);
  const int *q = s->d;
  int i = 0; int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { t = *q; t = K[i]; i++; }
  return t - t;
}
