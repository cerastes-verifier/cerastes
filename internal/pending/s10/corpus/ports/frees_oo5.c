// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/oo5.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 24: a result taken out of *p is read after x is freed.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static int *inside(int **p)
    CERASTES_REQUIRES(cerastes_reads(*p))
    CERASTES_ENSURES(r, cerastes_reads(*p) && r == *p)
{
  return *p;
}
int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  int *r = inside(&x);
  free(x);
  return r ? *r : 0;
}
