// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/frees/f10.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 15: a function said to return an owner returns p + 1, which the caller frees.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_OWNING static char *mk(void)
{
  char *p = (char *)malloc(8);
  if (p == NULL) {
    return NULL;
  }
  return p + 1;
}
int main(void)
{
  free(mk());
  return 0;
}
