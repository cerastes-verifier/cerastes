// expect: error invariant-preserved @ L18
// mode: c23, c++20
// twin: tests/memory/char_forall_fill.c
// Pins: 0061 item 9: the filler stores 0 instead of v, so the quantified invariant (every byte below i is v) is not preserved
// Pre-registered from record 0075 item 1 (Part A), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool is_v_s(int k, const signed char *p, int n, signed char v)
{
  return !(0 <= k && k < n) || p[k] == v;
}

void fill_s(signed char *p, int n, signed char v)
    CERASTES_REQUIRES(cerastes_owns_range(p, n))
    CERASTES_ENSURES(cerastes_owns_range(p, n) && cerastes_forall(is_v_s, p, n, v))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(is_v_s, p, i, v))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    p[i] = 0;
    i++;
  }
}
