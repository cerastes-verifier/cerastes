// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/u_assign_arg.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, f(x = mk()) is two statements.
// Wrong, at line 30: f(x = mk()) passes a copy of an owner which f frees; the caller frees x too.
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
static void f(struct s a)
    CERASTES_REQUIRES(a.p == NULL || cerastes_owns_block(a.p))
{
  free(a.p);
}
int main(void)
{
  struct s x = {};
  x = mk();
  f(x);
  free(x.p);
  return 0;
}
