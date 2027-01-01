// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/f9.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the parameter is marked owning.
// Wrong, at line 17: a callee frees a local array passed to it.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static void take(CERASTES_OWNING char *p)
{
  free(p);
}
int main(void)
{
  char a[8] = {};
  char *p = a;
  take(p);
  return 0;
}
