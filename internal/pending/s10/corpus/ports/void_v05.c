// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/void/v05.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 18: a dangling void * is written after the free.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  int *b = (int *)malloc(sizeof(int));
  if (b == NULL) {
    return 0;
  }
  void *v = b;
  free(b);
  memset(v, 0, 4);
  return 0;
}
