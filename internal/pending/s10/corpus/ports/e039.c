// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/round7/e039.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the block of calloc(2) is a local array of two (a counted calloc is not taken).
// Wrong, at line 23: (o.t + two())->x on a block of two elements.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct T { int x; int y; };
struct O { struct T *t; int n; };
static int two(void)
    CERASTES_ENSURES(r, r == 2)
{
  return 2;
}
int main(void)
{
  struct O o = {};
  struct T p[2] = {};
  o.n = 2;
  o.t = p;
  if (o.t != NULL) {
    (o.t + two())->x = 1;
  }
  return 0;
}
