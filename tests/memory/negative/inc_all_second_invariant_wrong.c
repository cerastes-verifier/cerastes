// expect: error invariant-preserved @ L18
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, session 4): the twin of inc_all_second_invariant.c whose loop also writes `a[i + 1]` (under `i + 1 < n`): after `i = i + 1` the element `a[i]` is in the range `k >= i` the invariant says is unchanged, but it was just set to 0: `invariant-preserved` once, at the invariant
// Pre-registered from record 0065 item 14 and spike S52 (d), before any run in this file: one invariant-preserved at the marked line, both modes (the category and the line are my reading: confirmed at the first run)
#include <cerastes.h>

CERASTES_PURE bool unchanged_from(int k, const int *a, int n, int i)
{
  return !(i <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void clear_all(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(unchanged_from, a, n, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = 0;
    if (i + 1 < n) {
      a[i + 1] = 0;
    }
    i = i + 1;
  }
}
