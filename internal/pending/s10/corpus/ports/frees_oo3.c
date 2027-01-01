// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/oo3.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 24: two arguments reach one object; the callee frees through one and reads through the other.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static int f(int **p, const int *q)
    CERASTES_REQUIRES(cerastes_owns(*p) && (*p == NULL || cerastes_owns_block(*p)) && (q == NULL || cerastes_reads(*q)))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == NULL && (q == NULL || cerastes_reads(*q)))
{
  free(*p);
  *p = NULL;
  return q ? *q : 0;
}
int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  int r = f(&x, x);
  free(x);
  return r;
}
