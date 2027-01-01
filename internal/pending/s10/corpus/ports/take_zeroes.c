// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind3/take-zeroes-decreasing-count.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, calloc of 1 and of 3 are malloc with a count in a variable.
// Wrong, at line 24: h.g[3] of a block of three after a sibling buffer is taken.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct h { unsigned n; int *f; int *g; };
int main(void)
{
  struct h h = {};
  int m = 1;
  int k = 3;
  int *a = (int *)malloc(m * sizeof(int));
  int *b = (int *)malloc(k * sizeof(int));
  h.f = a;
  h.g = b;
  h.n = 1U;
  free(h.f);
  h.f = NULL;
  h.n = 0U;
  if (h.g != NULL) {
    h.g[3] = 1;
  }
  free(h.g);
  return 0;
}
