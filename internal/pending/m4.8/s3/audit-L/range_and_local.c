#include <cerastes.h>
#include <stdlib.h>

void f(int *a, int k)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && 0 <= k && k < 2 && a[k] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  *q = 0;
  int h[2] = {1, 1};
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(h[k] == 0 || a[k] == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  
  free(q);
}
