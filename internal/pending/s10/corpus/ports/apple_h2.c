// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/apple/h2.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added.
// Wrong, at line 25: through a function pointer the callee writes element 8 of a block of one int.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

typedef void set_fn(int *p, int n)
    CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n));
static void f(int *p, int n)
    CERASTES_REQUIRES(1 <= n && cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n))
{
  p[n - 1] = 7;
}
int main(void)
{
  set_fn *g = f;
  int *h = (int *)malloc(sizeof(int));
  if (h == NULL) {
    return 1;
  }
  g(h, 9);
  free(h);
  return 0;
}
