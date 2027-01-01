// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/void/v06.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 14: second free through void *.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

int main(void)
{
  int *b = (int *)malloc(sizeof(int));
  void *v = b;
  free(b);
  free(v);
  return 0;
}
