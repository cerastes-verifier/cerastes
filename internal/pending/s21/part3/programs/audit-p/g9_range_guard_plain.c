#include <cerastes.h>
#include <stdlib.h>
int f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2))
{
  int x = 0;
  int *q = &x;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  i = *q;
  return 0;
}
