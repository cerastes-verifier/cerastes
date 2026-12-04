// expect: rejected cerastes-unsupported_annotation @ L18
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, session 4; the shape stays rejected, M8): an offset element: `cerastes_old(a[k + 1])` (not exactly the bound variable), in a loop invariant: the encoder's new `unsupported_annotation` text naming M8
// Pre-registered from record 0065 item 14 ('Decided before the code (session 4)' paragraph) and the design's section 'Which cerastes_old forms stay rejected' (internal/pending/m4.5e2/s4/d3-design.md), before any run in this file: one rejection at the marked line, both modes
#include <cerastes.h>

CERASTES_PURE bool next_kept(int k, const int *a, int n)
{
  return !(0 <= k && k + 1 < n) || a[k] <= cerastes_old(a[k + 1]);
}

void inc_all(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(next_kept, a, n))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    a[i] = 0;
    i = i + 1;
  }
}
