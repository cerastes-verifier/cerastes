#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int keep(const int *x)
    CERASTES_REQUIRES(cerastes_reads(*x))
    CERASTES_ENSURES(r, cerastes_live(x) && r == 0)
{ (void)x; return 0; }
void watchc(const char *x) CERASTES_REQUIRES(cerastes_live(x)) { (void)x; }
void keepc(const char *x) CERASTES_REQUIRES(cerastes_reads(*x)) { (void)x; }
static const int K[4] = {1, 2, 3, 4};
static int flag(void) CERASTES_ENSURES(r, r == 0 || r == 1) { return 1; }

int f(const int *p, int *w)
    CERASTES_REQUIRES(cerastes_reads(*p) && cerastes_owns(*w))
    CERASTES_ENSURES(cerastes_reads(*p) && cerastes_owns(*w))
{
  int *m = (int *)malloc(sizeof(int)); free(m);
  int *c = (int *)&K[1];
  int *d = (int *)p;
  if (flag()) { d = c; }
  int i = 0; int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { t = *p; *d = i; *w = i; i++; }
  return t - t;
}
