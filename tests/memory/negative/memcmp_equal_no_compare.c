// expect: error postcondition @ L19
// mode: c23, c++20
// twin: tests/memory/verifast/memcmp.c
// Pins: memcmp.c, a missing comparison in the helper: `vf_equal` omits `a[i] == b[i]`, so its first `ensures` (`!r || cerastes_forall(vf_same, a, b, i, n)`) fails at `return`; the second `ensures` and the recursion (`i + 1 <= n`, measure `n - i`) hold; the one error is `postcondition` at the helper's `return` (UNSURE: that the second `ensures` is not also reported)
// Pre-registered from the port's own claims (record 0075 Part P), before any run: postcondition at the marked line
#include <cerastes.h>

CERASTES_PURE bool vf_same(int k, const char *a, const char *b, int i, int n)
{
  return !(i <= k && k < n) || a[k] == b[k];
}

CERASTES_PURE bool vf_equal(const char *a, const char *b, int i, int n)
    CERASTES_REQUIRES(0 <= i && i <= n && cerastes_reads_range(a, n) && cerastes_reads_range(b, n))
    CERASTES_ENSURES(r, !r || cerastes_forall(vf_same, a, b, i, n))
    CERASTES_ENSURES(r, r || !cerastes_forall(vf_same, a, b, i, n))
    CERASTES_DECREASES(n - i)
{
  return i == n || vf_equal(a, b, i + 1, n);  // <- here
}

int vf_memcmp(const char *p1, const char *p2, int count)
    CERASTES_REQUIRES(0 <= count && cerastes_reads_range(p1, count) && cerastes_reads_range(p2, count))
    CERASTES_ENSURES(r, cerastes_reads_range(p1, count) && cerastes_reads_range(p2, count) && (r == 0) == vf_equal(p1, p2, 0, count))
{
  int result = 0;
  int i = 0;
  CERASTES_INVARIANT(0 <= i && i <= count && cerastes_forall(vf_same, p1, p2, 0, i) && result == 0)
  CERASTES_DECREASES(count - i)
  for (;; i++) {
    if (i == count) {
      break;
    }
    if (p1[i] < p2[i]) {
      result = -1;
      break;
    }
    if (p1[i] > p2[i]) {
      result = 1;
      break;
    }
  }
  return result;
}
