#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
int *get(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(q, q == NULL || cerastes_owns_block(q));
int f(int *a, int n)
    CERASTES_REQUIRES(1 <= n && n <= 100 && cerastes_reads_range(a, 0))
    CERASTES_ENSURES(r, cerastes_reads_range(a, 0))
{
  int *p = get(n);
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 1)
  CERASTES_DECREASES(1 - i)
  while (i < 1) {
    p[0] = 1;
    i++;
  }
  free(p);
  return 0;
}
