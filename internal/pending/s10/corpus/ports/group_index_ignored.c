// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind3/group-index-ignored.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the two arrays are not const.
// Wrong, at line 17: a length raised on one struct of an array is used to index another's short array.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct h { int n; int *f; };
static int A[1] = {};
static int B[3] = {};
int main(void)
{
  struct h x[2] = {{1, A}, {1, A}};
  x[0].n = 3;
  x[1].f = B;
  return x[0].f[2];
}
