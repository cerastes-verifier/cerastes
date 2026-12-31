#include <cerastes.h>
#include <stdlib.h>
int f(void)
{
  int *q = (int *)malloc(sizeof(int));
  if (q != NULL) {
    *q = 1;
  }
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) {
    free(q);
    return 0;
  }
  *h = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(cerastes_owns_block(h))
  CERASTES_INVARIANT(*h == 0 || q == NULL || cerastes_owns_block(q))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    i = i + 1;
  }
  free(q);
  free(h);
  return 0;
}
