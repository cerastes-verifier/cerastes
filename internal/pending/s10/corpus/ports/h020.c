// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/round7/h020.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the unused bit-field and copies are removed; the block of calloc(2) is a local array of two.
// Wrong, at line 20: (p + c)->arr with c the element count, then a write through it.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct T { int x; int arr[2]; };
static int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int main(void)
{
  struct T a[2] = {};
  struct T *p = a;
  int c = two();
  int *ip = (p + c)->arr;
  ip[0] = 1;
  return 0;
}
