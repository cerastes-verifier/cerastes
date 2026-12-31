#include <cerastes.h>
#include <stdlib.h>
int f(int k)
    CERASTES_REQUIRES(k == 1)
    CERASTES_ENSURES(r, 1)
{
  int *v CERASTES_OWNING = NULL;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(k == 0 || cerastes_owns_block(v))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(v);
  return 0;
}
