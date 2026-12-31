#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int f(const int *p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(cerastes_reads(*p))
{
  int *m = (int *)malloc(sizeof(int)); free(m);
  int *d = (int *)p;
  int i = 0; int t = 0;
  CERASTES_INVARIANT(0 <= i && i <= 4)
  CERASTES_DECREASES(4 - i)
  while (i < 4) { t = *p; *d = i; i++; }
  return t - t;
}
