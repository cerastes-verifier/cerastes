// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/apple/h10_increment.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, a guard fixes argc = 1; calloc(4) is malloc and four stores.
// Wrong, at line 13: a[k]++ with k = argc + 200 on four ints.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

static int f(int *a, int n, int k)
    CERASTES_REQUIRES(0 < n && cerastes_owns_range(a, n) && 0 <= k)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  a[k]++;
  return a[0];
}
int main(int c, char **v)
{
  if (c != 1) {
    return 0;
  }
  int n = 4;
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return 9;
  }
  p[0] = 0;
  p[1] = 0;
  p[2] = 0;
  p[3] = 0;
  int r = f(p, 4, c + 200);
  free(p);
  return r;
}
