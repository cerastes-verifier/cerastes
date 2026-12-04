// expect: rejected cerastes-unsupported_expression @ L10
// mode: c23, c++20
// twin: tests/memory/inc_all_second_invariant.c
// Pins: 0065 item 14 (D3, session 4; the shape stays rejected, M8): a local pointer copy: the right shape `cerastes_old(a[k])`, but the quantifier's argument is `q`, a local `int *q = a;` and not a parameter, in a loop invariant: the VIR check's text naming M8 (record 0065 items 12 and 14; its category is confirmed at the first run)
// Pre-registered from record 0065 item 14 ('Decided before the code (session 4)' paragraph) and the design's section 'Which cerastes_old forms stay rejected' (internal/pending/m4.5e2/s4/d3-design.md), before any run in this file: one rejection, at the line of the `cerastes_old` in the pure function (L10), not at the invariant (the VIR check reports at the read), both modes (the line is from the first run of the local-copy twin; the category is unsupported_expression, the driver's category for a VIR check text)
#include <cerastes.h>

CERASTES_PURE bool unchanged_from(int k, const int *a, int n, int i)
{
  return !(i <= k && k < n) || a[k] == cerastes_old(a[k]);
}

void inc_all(int *a, int n)
    CERASTES_REQUIRES(cerastes_owns_range(a, n) && n >= 0)
    CERASTES_ENSURES(cerastes_owns_range(a, n))
{
  int *q = a;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(unchanged_from, q, n, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    q[i] = 0;
    i = i + 1;
  }
}
