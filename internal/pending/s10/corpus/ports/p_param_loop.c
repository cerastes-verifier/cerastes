// Ported from Safe C (github.com/safe-c-project/safe-c @ e1fc236614b7), clang/utils/safe-c/holes/blind2/p/p_param_loop.c.
// Licence of the origin: Apache-2.0 WITH LLVM-exception (the project's LICENSE.TXT). Changed for cerastes: Safe C's
// qualifiers removed, _Take written out, contracts added, the count is the constant 2.
// Wrong, at line 30: a callee stores one pointer in two owning members; each is freed.
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

struct n { int *l; };
static void put(struct n *a, int *k)
    CERASTES_REQUIRES(cerastes_owns_range(a, 2))
    CERASTES_ENSURES(cerastes_owns_range(a, 2) && a[0].l == k && a[1].l == k)
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= 2 && (i < 1 || a[0].l == k) && (i < 2 || a[1].l == k))
  CERASTES_DECREASES(2 - i)
  for (; i < 2; i++) {
    a[i].l = k;
  }
}
int main(void)
{
  struct n a[2] = {};
  int *k = (int *)malloc(sizeof(int));
  if (k == NULL) {
    return 1;
  }
  put(a, k);
  free(a[0].l);
  free(a[1].l);
  return 0;
}
