// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/mf_static_fn.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the two files (mf_static_fn, mf_static_fn2) are one.
// Wrong, at line 28: a function pointer returned by a call frees its argument, which is then written.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void cb_fn(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p));
static void fr(int *p)
    CERASTES_REQUIRES(cerastes_owns_block(p))
{
  free(p);
}
static cb_fn *get(void)
    CERASTES_ENSURES(r, r == fr)
{
  return fr;
}
int main(void)
{
  int *p = (int *)malloc(sizeof(int));
  if (p == NULL) {
    return 1;
  }
  get()(p);
  *p = 1;
  return 0;
}
