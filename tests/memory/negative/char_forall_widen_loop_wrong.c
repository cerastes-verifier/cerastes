// expect: error invariant-preserved @ L18
// mode: c23, c++20
// twin: tests/memory/char_forall_widen_loop.c
// Pins: Audit A's should-fix 1: the loop stores the unsigned reading of a negative signed char (src[i] + 256) where the invariant says the promoted value, so the invariant is not preserved
// Pre-registered from record 0075 item 1's exception F1 (Part A), before any run: invariant-preserved at the marked line
#include <cerastes.h>
#include <stddef.h>
CERASTES_PURE bool same_is(int k, const int *a, const signed char *b, int n)
{
  return !(0 <= k && k < n) || a[k] == b[k];
}

void widen_s(int *dst, const signed char *src, int n)
    CERASTES_REQUIRES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n))
    CERASTES_ENSURES(cerastes_owns_range(dst, n) && cerastes_reads_range(src, n) && cerastes_forall(same_is, dst, src, n))
{
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= n && cerastes_forall(same_is, dst, src, i))  // <- here
  CERASTES_DECREASES(n - i)
  while (i < n) {
    dst[i] = src[i] < 0 ? src[i] + 256 : src[i];
    i++;
  }
}
