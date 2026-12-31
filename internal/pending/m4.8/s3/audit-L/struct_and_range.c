#include <cerastes.h>
#include <stdlib.h>
struct s { int k; int d[2]; };
void f(struct s *a, int *c)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && cerastes_reads_range(c, 2) && a[0].k == 1 && c[0] == 1)
    CERASTES_ENSURES(cerastes_reads_range(a, 2))
{
  int *q = (int *)malloc(sizeof(int));
  if (q == NULL) {
    return;
  }
  *q = 0;
  
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0].k == 0 || c[0] == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  
  free(q);
}
