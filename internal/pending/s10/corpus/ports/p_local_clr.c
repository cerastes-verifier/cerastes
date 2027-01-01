// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/p_local_clr.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 27: a callee frees the buffer a local struct owns; the caller writes its copy.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct n { int *l CERASTES_OWNING; int v; };
static void clr(struct n *r)
    CERASTES_REQUIRES(cerastes_owns(*r))
    CERASTES_ENSURES(cerastes_owns(*r) && r->l == NULL)
{
  free(r->l);
  r->l = NULL;
}
int main(void)
{
  struct n a = {};
  int *k = (int *)malloc(sizeof(int));
  if (k == NULL) {
    return 1;
  }
  *k = 1;
  a.l = k;
  clr(&a);
  *k = 5;
  return 0;
}
