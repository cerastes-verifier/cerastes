// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/u_assign_val.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, y = x = mk() is two statements.
// Wrong, at line 27: y = x = mk() copies an owner; both are freed.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct s { int *p; };
static struct s mk(void)
    CERASTES_ENSURES(r, r.p == NULL || cerastes_owns_block(r.p))
{
  struct s x = {};
  x.p = (int *)malloc(sizeof(int));
  if (x.p != NULL) {
    *x.p = 0;
  }
  return x;
}
int main(void)
{
  struct s x = {};
  struct s y = {};
  x = mk();
  y = x;
  free(y.p);
  free(x.p);
  return 0;
}
