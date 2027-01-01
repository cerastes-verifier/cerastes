// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/round13/macro-view-shadow.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the macro is written out once; clobber is removed.
// Wrong, at line 26: a struct holds the address of an inner block's local and is read after the block.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct V { const int *p; };
static int look(struct V v)
    CERASTES_REQUIRES(v.p == NULL || cerastes_reads(*v.p))
    CERASTES_ENSURES(v.p == NULL || cerastes_reads(*v.p))
{
  return v.p ? *v.p : 0;
}
int main(void)
{
  int r = 0;
  {
    struct V v = {};
    {
      int x = 5;
      v.p = &x;
      r = look(v);
    }
    r = look(v);
  }
  return r == 5 ? 0 : 1;
}
