// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind3/group-base-reassigned.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the two arrays are not const.
// Wrong, at line 20: p is re-aimed at y; x's short array is indexed with y's length.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct h { int n; int *f; };
static int A[1] = {};
static int B[3] = {};
int main(void)
{
  struct h x = {1, A};
  struct h y = {1, A};
  struct h *p = &x;
  p->n = 3;
  p = &y;
  p->f = B;
  return x.f[2];
}
