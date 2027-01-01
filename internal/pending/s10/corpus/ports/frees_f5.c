// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/f5.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the parameter is marked owning.
// Wrong, at line 17: a callee frees a copy of its pointer; the caller passes the address of a local.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static void f(CERASTES_OWNING int *p)
{
  int *q = p;
  free(q);
}
int main(void)
{
  int x = 0;
  f(&x);
  return 0;
}
