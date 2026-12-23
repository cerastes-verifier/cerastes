#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void keep(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
void back(int *p)
    CERASTES_ENSURES(cerastes_reads(*p));
int f(int *a, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100 && cerastes_owns_range(a, 0))
    CERASTES_ENSURES(r, cerastes_owns_range(a, 0))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 1;
  keep(p);
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    p[1] = 2;
    i++;
  }
  back(p);
  free(p);
  return 0;
}
