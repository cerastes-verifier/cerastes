#include <cerastes.h>
#include <stdlib.h>
int f(int *a)
    CERASTES_REQUIRES(cerastes_reads_range(a, 2) && a[0] == 1)
    CERASTES_ENSURES(r, cerastes_reads_range(a, 2))
{
  int *v CERASTES_OWNING = (int *)calloc(1, sizeof(int));
  if (v == NULL) {
    return 0;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 3)
  CERASTES_INVARIANT(a[0] == 0 || cerastes_owns_block(v))
  CERASTES_DECREASES(3 - i)
  while (i < 3) {
    if (i == 1) {
      free(v);
      v = NULL;
    }
    i = i + 1;
  }
  free(v);
  return 0;
}
