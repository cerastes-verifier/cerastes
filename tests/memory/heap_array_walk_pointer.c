// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 item 19 and item 13 narrowed (Part H1; the tutorial's walking pointer, doc/modules/ROOT/examples/tutorial/arrays_walk.c, over a heap block): `int *q = p` copies the pointer to a `malloc(n * sizeof(int))` block, a `for` loop stepped by `i++, q++` writes `*q = 0` with the counter invariant `q == p + i`, the quantified `zero_at(p, i)` and `0 <= i <= n`, then `p[n - 1]` is read through `p` and `free(p)` consumes the whole n-slot block (the loop place over the block at `p`'s entry value, the stepped copy `q` inside it)
// Pre-registered from record 0065 items 19 and 13 (as narrowed), before any run; verifies in both modes; UNSURE: (a) item 13 is narrowed to a copy of a range PARAMETER, a copy of a heap pointer LOCAL stepped in the loop may be refused or draw a false alarm (fail closed: it then becomes a pin, M8), (b) whether the stepped `q` needs the automatic `WF(q)` conjunct beside the heap place, (c) the time (the tutorial's walk alone is a few seconds)
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool zero_at(int k, const int *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}

int walk_zero(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || r == 0)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int *q = p;
  int i = 0;
  CERASTES_INVARIANT(q == p + i && 0 <= i && i <= n && cerastes_forall(zero_at, p, i))
  CERASTES_DECREASES(n - i)
  for (; i < n; i++, q++) {
    *q = 0;
  }
  int s = 0;
  if (n > 0) {
    s = p[n - 1];
  }
  free(p);
  return s;
}
