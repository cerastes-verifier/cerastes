// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 16, 17 ("A borrow of the block is no new rule"): an n-slot block lent to a callee that requires and ensures `cerastes_owns_range(q, n)`: the range rows of record 0060 lend the elements and give them back, the token stays with the caller, the caller reads the slot the callee wrote and then `free`s the whole block. the block is filled first (a loop with a quantified invariant), so `q` is a plain parameter: a `ref_to_uninit` `q` may not be read by the `ensures` (record 0042 item 6)
// Pre-registered from record 0065 items 16 and 17 (the borrow line), before any run; verifies in both modes; UNSURE: (a) the fill loop's quantified invariant giving every slot a value so that the plain range parameter is accepted at the call, (b) `1 <= n` against the block's length: `len(block_of(p)) == n` from the counted view, so the range `owns_range(p, n)` is the whole block
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool zero_at(int k, const int *a, int m)
{
  return !(0 <= k && k < m) || a[k] == 0;
}
void bump(int *q, int n)
    CERASTES_REQUIRES(cerastes_owns_range(q, n) && 1 <= n)
    CERASTES_ENSURES(cerastes_owns_range(q, n) && q[n - 1] == 9)
{
  q[n - 1] = 9;
}

int borrow_then_free(int n)
    CERASTES_REQUIRES(1 <= n && n <= 100)
    CERASTES_ENSURES(r, r == 9 || r == -1)
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(zero_at, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i = i + 1;
  }
  bump(p, n);
  int v = p[n - 1];
  free(p);
  return v;
}
