// expect: error overflow @ L21
// expect: error permission @ L21
// expect: error postcondition @ L21
// mode: c23, c++20
// twin: tests/memory/verifast/memcmp.c
// Pins: memcmp.c, a recursive call over a wider range (a twin for the permission rows of the recursive call): `vf_equal(a, b, i + 1, n + 1)` asks for `a[0..n + 1)` and `b[0..n + 1)`, which the function does not hold, and the argument `n + 1` may overflow; all three errors stand at the one call: `overflow`, `permission` (the range of `a`; the same row of `b` prints no second error) and a `postcondition` of the helper
// Pre-registered from the port's own claims (record 0075 Part P), before any run: permission at the marked line. First-run correction (question 160): the first run printed three errors at that line, `overflow` (`n + 1`), `permission` (`a[0..n + 1)` without owning it) and `postcondition` (a clause of `vf_equal`), the same line, one cause (the wider call); the expectation `permission` alone was UNSURE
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
  return i == n || (a[i] == b[i] && vf_equal(a, b, i + 1, n + 1));  // <- here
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
