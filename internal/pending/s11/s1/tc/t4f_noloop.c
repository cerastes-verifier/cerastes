#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
void keep(int *p)
    CERASTES_REQUIRES(cerastes_reads(*p));
int f(int *a, int n)
    CERASTES_REQUIRES(2 <= n && n <= 100)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  p[0] = 1;
  keep(p);
  p[1] = 2;
  abort();
  return 0;
}
