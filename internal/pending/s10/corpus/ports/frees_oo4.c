// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/oo4.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 26: the same out argument twice: freed through one name, read through a copy from the other.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static int two(int **p, int **q)
    CERASTES_REQUIRES(cerastes_owns(*p) && (*p == NULL || cerastes_owns_block(*p)))
    CERASTES_REQUIRES(cerastes_reads(*q) && (*q == NULL || cerastes_reads(**q)))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == NULL)
{
  int *b = *q;
  free(*p);
  *p = NULL;
  return b ? *b : 0;
}
int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  int r = two(&x, &x);
  free(x);
  return r;
}
