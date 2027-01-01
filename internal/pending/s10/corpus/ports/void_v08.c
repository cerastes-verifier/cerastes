// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/void/v08.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 14: memset of 8 bytes through void * on char[4].
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>

int main(void)
{
  char a[4] = {};
  void *v = a;
  memset(v, 1, 8);
  return a[0];
}
