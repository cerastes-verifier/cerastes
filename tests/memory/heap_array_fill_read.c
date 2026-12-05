// expect: verified
// expect: native-ok
// mode: c23, c++20
// Pins: 0065 items 16, 17, 19 (Part H1; S53 (e)): `malloc(n * sizeof(int))` for a non-constant `n` gives a block of `n` slots (the count threaded into the view, trap T4): a fill loop writes `p[i]` for `i < n`, the invariant `cerastes_forall(small_at, p, i)` names the pointer LOCAL `p`, a second loop reads the block back and sums it, `free(p)` consumes the whole block; the loops take the block as a range place over `[0, len)` (item 19)
// Pre-registered from record 0065 items 16, 17 and 19, before any run; verifies in both modes; UNSURE: (a) after the fill loop the cells' flags are set only through the loop's invariant (a `malloc`'d block starts with unknown flags, record 0059 item 8 keeps flags, it does not set them): if the second loop's reads of `p[j]` report `uninitialized`, the loop place must give the flags of the written slots (the rule the merge sort also needs), (b) the quantifier over a pointer local whose block is an `n`-slot heap block
#include <cerastes.h>
#include <stddef.h>
#include <stdlib.h>

CERASTES_PURE bool small_at(int k, const int *a, int n)
{
  return !(0 <= k && k < n) || (0 <= a[k] && a[k] <= 100);
}

int fill_and_sum(int n)
    CERASTES_REQUIRES(0 <= n && n <= 100)
    CERASTES_ENSURES(r, r == -1 || (0 <= r && r <= 10000))
{
  int *p = (int *)malloc(n * sizeof(int));
  if (p == NULL) {
    return -1;
  }
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(small_at, p, i))
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = i;
    i++;
  }
  int s = 0;
  int j = 0;
  CERASTES_INVARIANT(0 <= j && j <= n && 0 <= s && s <= 100 * j && cerastes_forall(small_at, p, n))
  CERASTES_DECREASES(n - j)
  while (j < n) {
    s += p[j];
    j++;
  }
  free(p);
  return s;
}
