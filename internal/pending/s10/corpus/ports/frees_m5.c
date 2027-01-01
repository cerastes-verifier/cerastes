// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/m5.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, alloca(8) is written as a local array: the same lifetime.
// Wrong, at line 12: a callee hands out, through a struct, a pointer to its own frame.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct V { char *p; };
static void f(struct V *out)
    CERASTES_REQUIRES(cerastes_owns(*out))
    CERASTES_ENSURES(cerastes_owns(*out) && out->p != NULL && cerastes_owns(*out->p))
{
  char b[8] = {};
  b[0] = 1;
  struct V v = {b};
  *out = v;
}
int main(void)
{
  struct V v = {};
  f(&v);
  return v.p ? *v.p : 0;
}
