// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/f11.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the block is one int.
// Wrong, at line 21: a callee frees a copy of a member's block; the owner frees it again.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct O { int *p; };
static void f(struct O *o)
    CERASTES_REQUIRES(cerastes_reads(*o) && (o->p == NULL || cerastes_owns_block(o->p)))
    CERASTES_ENSURES(cerastes_reads(*o))
{
  int *q = o->p;
  free(q);
}
int main(void)
{
  struct O o = {(int *)malloc(sizeof(int))};
  f(&o);
  free(o.p);
  return 0;
}
