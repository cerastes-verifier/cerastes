#include <cerastes.h>
#include <stdlib.h>

void f(int *a, int n)
    CERASTES_REQUIRES((n == 0 || cerastes_reads_range(a, 2)) && n == 1 && a[0] == 1)
    CERASTES_ENSURES(true)
{
  
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  *q = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
}
