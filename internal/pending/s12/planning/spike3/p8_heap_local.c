#include <cerastes.h>
#include <stdlib.h>
int probe(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_block(q) && 0 <= n && n <= 10)
    CERASTES_ENSURES(r, cerastes_owns_block(q) && -1 <= r && r <= 1)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return -1;
  }
  *p = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n)
  CERASTES_DECREASES(n - i)
  while (i < n) {
    *p = i;
    if (i == 3) {
      free(p);
      return 1;
    }
    i++;
  }
  free(p);
  return 0;
}
