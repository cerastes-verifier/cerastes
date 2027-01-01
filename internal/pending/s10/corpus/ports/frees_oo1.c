// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/oo1.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 27: a borrow of x lives across a callee that frees what x owns.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static void drop(int **p)
    CERASTES_REQUIRES(cerastes_owns(*p) && (*p == NULL || cerastes_owns_block(*p)))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == NULL)
{
  free(*p);
  *p = NULL;
}

int main(void)
{
  int *x = (int *)malloc(sizeof(int));
  if (x == NULL) {
    return 0;
  }
  *x = 1;
  int *b = x;
  drop(&x);
  free(x);
  return b ? *b : 0;
}
