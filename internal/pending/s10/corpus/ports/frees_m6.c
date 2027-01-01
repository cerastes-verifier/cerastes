// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/m6.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, alloca(8) is written as a local array: the same lifetime.
// Wrong, at line 12: a callee stores a pointer to its frame in the caller's struct, which the caller frees.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct O { char *p; };
static void f(struct O *o)
    CERASTES_REQUIRES(cerastes_owns(*o))
    CERASTES_ENSURES(cerastes_owns(*o) && o->p != NULL && cerastes_owns_block(o->p))
{
  char b[8] = {};
  o->p = b;
}
int main(void)
{
  struct O o = {};
  f(&o);
  free(o.p);
  return 0;
}
